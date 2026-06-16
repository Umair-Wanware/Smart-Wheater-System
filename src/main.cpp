#include "stm32f1xx_hal.h"
#include "SystemClockConfig.h"
#include "app.hpp"
#include "uart_drivers.h"

extern "C" {
    #include "FreeRTOS.h"
    #include "task.h"
}

int main(void){
    HAL_Init();
    SystemClock_Config();
    App_Start();

    vTaskStartScheduler();
    while(true);
}