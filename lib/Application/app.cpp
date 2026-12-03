#include "app.hpp"
#include "i2c_drivers.h"
#include "adc_drivers.h"
#include "uart_drivers.h"
#include "bme280.hpp"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "error_handler.hpp"

#include "stm32f1xx_hal.h"

#include <string.h>
#include "stdint.h"
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

volatile uint32_t idleCounter = 0;
extern "C" {
    void vApplicationIdleHook(void){
        idleCounter++;
        __WFI();
    }
    void vApplicationMallocFailedHook(void){
        taskDISABLE_INTERRUPTS();
        while(1);
    }
    void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName){
        (void)xTask;
        (void)pcTaskName;
        taskDISABLE_INTERRUPTS();
        while(1);
    }
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[ configMINIMAL_STACK_SIZE ];

    void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer,
                                    StackType_t **ppxIdleTaskStackBuffer,
                                    configSTACK_DEPTH_TYPE *pulIdleTaskStackSize )
                                    {
                                        *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
                                        *ppxIdleTaskStackBuffer = uxIdleTaskStack;
                                        *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
                                    }

    #if ( configUSE_TIMERS == 1 )
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[ configTIMER_TASK_STACK_DEPTH ];

    void vApplicationGetTimerTaskMemory( StaticTask_t **ppxTimerTaskTCBBuffer,
                                     StackType_t **ppxTimerTaskStackBuffer,
                                     configSTACK_DEPTH_TYPE *pulTimerTaskStackSize ){
                                        *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
                                        *ppxTimerTaskStackBuffer = uxTimerTaskStack;
                                        *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
                                     }
                                     #endif
}

struct WeatherData{
    float temperature, pressure, humidity;
    char tempTrend, humidityTrend, pressureTrend;
};

class SensorTask {
    public:
    SensorTask(QueueHandle_t sQ) : sensorQueue(sQ) {}
    void Start(){
        xTaskCreate(vSensorTask, "SENSOR", 256, this, 4, nullptr);
    }
    private:
    QueueHandle_t sensorQueue;
    static void vSensorTask(void *pvPara){
        SensorTask *task = static_cast<SensorTask*>(pvPara);
        task->run();
    }
    void run(){
        WeatherData data;
        BME280 bme(&hi2c);

        if(!bme.init()){
            vTaskDelete(NULL);
        }

        TickType_t lastWakeTime = xTaskGetTickCount();
        const TickType_t interval = pdMS_TO_TICKS(1000);

        float filteredTemp = 0.0f;
        float filteredHumidity = 0.0f;
        float filteredPressure = 0.0f;
        bool firstRun = true;
        constexpr float alpha = 0.1f;

        float prevTemp = 0.0f, prevHumidity = 0.0f, prevPressure = 0.0f;

        while(true){
            float rawTemp = bme.readTemperature();
            float rawHumidity = bme.readHumidity();
            float rawPressure = bme.readPressure();

            if(firstRun){
                filteredTemp = rawTemp;
                filteredHumidity = rawHumidity;
                filteredPressure = rawPressure;
                firstRun = false;
            }

            filteredTemp = alpha * rawTemp + (1 - alpha) * filteredTemp;
            filteredHumidity = alpha * rawHumidity + (1 - alpha) * filteredHumidity;
            filteredPressure = alpha * rawPressure + (1 - alpha) * filteredPressure;

            if(firstRun){
                prevTemp = filteredTemp;
                prevHumidity = filteredHumidity;
                prevPressure = filteredPressure;
            }

            data.temperature = filteredTemp;
            data.humidity = filteredHumidity;
            data.pressure = filteredPressure;

            float tempDelta = filteredTemp - prevTemp;
            float humidityDelta = filteredHumidity - prevHumidity;
            float pressureDelta = filteredPressure - prevPressure;

            if(tempDelta > 0.2f) data.tempTrend = '+';
            else if(tempDelta < -0.2f) data.tempTrend = '-';
            else data.tempTrend = 's';

            if(humidityDelta > 0.1f) data.humidityTrend = '+';
            else if(humidityDelta < -0.1f) data.humidityTrend = '-';
            else data.humidityTrend = 's';

            if(pressureDelta > 0.5f) data.pressureTrend = '+';
            else if(pressureDelta < -0.5f) data.pressureTrend = '-';
            else data.pressureTrend = 's';

            prevTemp = filteredTemp;
            prevHumidity = filteredHumidity;
            prevPressure = filteredPressure;

            xQueueSend(sensorQueue, &data, 0);
            if(xQueueSend(sensorQueue, &data, 0) != pdPASS){
                Error_Handler("Failed to send data to the queue");
            }            
            vTaskDelayUntil(&lastWakeTime, interval);
        }
    }
};

class DisplayTask {
    public:
    DisplayTask(QueueHandle_t sQ) : sensorQueue(sQ) {}
    void Start(){
        xTaskCreate(vDisplayTask, "DISPLAY", 384, this, 3,  nullptr);
    }
    private:
    QueueHandle_t sensorQueue;
    static void vDisplayTask(void *pvPara){
        DisplayTask *task = static_cast<DisplayTask*>(pvPara);
        task->run();
    }
    void run(){
        ssd1306_Init();
        ssd1306_Fill(Black);
        ssd1306_UpdateScreen();
        WeatherData data;
        char buffer[48];

        while(true){
            if(xQueueReceive(sensorQueue, &data, portMAX_DELAY) == pdPASS){
                uint16_t humidity = static_cast<uint16_t>(data.humidity * 10);
                uint16_t pressure = static_cast<uint16_t>(data.pressure);
                uint16_t temperature = static_cast<uint16_t>(data.temperature * 10);

                ssd1306_Fill(Black);
                ssd1306_SetCursor(0, 0);
                snprintf(buffer, sizeof(buffer), "Temperature: %d.%dC %c", temperature / 10, temperature % 10, data.tempTrend);
                ssd1306_WriteString(buffer, Font_6x8, White);
                ssd1306_SetCursor(0, 10);
                snprintf(buffer, sizeof(buffer), "Humidity: %d.%d%% %c", humidity / 10, humidity % 10, data.humidityTrend);
                ssd1306_WriteString(buffer, Font_6x8, White);
                ssd1306_SetCursor(0, 20);
                snprintf(buffer, sizeof(buffer), "Pressure: %.2dhPa %c", pressure, data.pressureTrend);
                ssd1306_WriteString(buffer, Font_6x8, White);
                ssd1306_UpdateScreen();
            }
        }
    }
};

void App_Start(void){
    ADC_Init();
    UART_Init();
    I2C_Init();

    static QueueHandle_t sensorQueue = xQueueCreate(3, sizeof(WeatherData));

    static SensorTask sensorTask(sensorQueue);
    sensorTask.Start();
    static DisplayTask displayTask(sensorQueue);
    displayTask.Start();
}