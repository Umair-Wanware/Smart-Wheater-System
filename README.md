# 🌦️ Smart Weather Monitoring System

A professional embedded weather monitoring system built using **STM32F103R4**, **C++**, **PlatformIO**, and the **STM32 HAL** framework. The project follows a modular object-oriented architecture and demonstrates embedded software engineering practices including hardware abstraction, sensor drivers, task management, and real-time monitoring.

---

## 📌 Features

- 🌡️ Temperature Monitoring
- 💧 Humidity Monitoring
- 🌬️ Atmospheric Pressure Measurement
- 📈 Weather Trend Detection
- 📟 OLED Display Interface
- 🖥️ UART Serial Monitoring
- 📊 Periodic Sensor Sampling
- 🔄 Automatic Data Refresh
- ⚙️ Modular Driver Architecture
- 🧩 Object-Oriented C++ Design
- 🔧 HAL Based Peripheral Drivers
- 🚀 PlatformIO Build System

---

## Hardware

| Component | Description |
|-----------|-------------|
| MCU | STM32F103R4 (Blue Pill) |
| Sensor | BME280 |
| Display | SSD1306 OLED (128x64) |
| Interface | I2C |
| Debug | USART1 |

---

## Software Stack

- C++17
- STM32 HAL
- PlatformIO
- VS Code
- Git

---

## Project Structure

```
WeatherSystem
│
├── include/
│   ├── app.hpp
│   ├── weather.hpp
│   ├── display.hpp
│   ├── uart.hpp
│   ├── bme280.hpp
│   └── config.hpp
│
├── src/
│   ├── main.cpp
│   ├── app.cpp
│   ├── weather.cpp
│   ├── display.cpp
│   ├── uart.cpp
│   └── bme280.cpp
│
├── lib/
│   ├── drivers/
│   ├── oled/
│   └── sensors/
│
├── platformio.ini
└── README.md
```

---

## System Architecture

```
                +------------------+
                |    STM32F103R4   |
                +---------+--------+
                          |
              +-----------+-----------+
              |                       |
          I2C Bus                 USART1
              |                       |
      +-------+------+          Serial Terminal
      |              |
  BME280 Sensor   SSD1306 OLED
```

---

## Weather Parameters

### Temperature

- Celsius (°C)

### Humidity

- Relative Humidity (%)

### Pressure

- hPa

### Altitude (Optional)

- Calculated using pressure

---

## Display Information

The OLED continuously displays:

```
Temperature : 27.5 C
Humidity    : 58 %
Pressure    : 1008 hPa
Trend       : Rising
```

---

## UART Output

Example:

```
----------------------------------------
Temperature : 27.53 C
Humidity    : 58.21 %
Pressure    : 1008.64 hPa
Trend       : Stable
----------------------------------------
```

---

## Driver Modules

### BME280 Driver

- Initialization
- Temperature Reading
- Humidity Reading
- Pressure Reading
- Sensor Calibration
- Error Handling

### OLED Driver

- Screen Initialization
- Text Rendering
- Cursor Control
- Screen Refresh

### UART Driver

- Initialization
- Formatted Output
- Debug Logging

---

## Application Flow

```
System Boot
      │
      ▼
HAL Initialization
      │
      ▼
Peripheral Initialization
      │
      ▼
BME280 Initialization
      │
      ▼
OLED Initialization
      │
      ▼
Read Sensor Values
      │
      ▼
Process Data
      │
      ▼
Update OLED
      │
      ▼
Send UART Data
      │
      ▼
Delay
      │
      └──────────────► Repeat
```

---

## Design Principles

- Object-Oriented Programming
- Modular Architecture
- Driver Abstraction
- Separation of Concerns
- Reusable Components
- Easy Scalability
- Clean Code Practices

---

## Technologies Used

- Embedded C++
- STM32 HAL
- PlatformIO
- Git
- VS Code
- I2C Communication
- UART Communication

---

## Build

Clone the repository:

```bash
git clone https://github.com/yourusername/WeatherSystem.git
```

Open in PlatformIO:

```bash
pio run
```

Upload firmware:

```bash
pio run --target upload
```

Monitor UART:

```bash
pio device monitor
```

---

## Future Improvements

- Wi-Fi Support (ESP32)
- MQTT Communication
- Weather Forecast Integration
- SD Card Data Logging
- Web Dashboard
- Bluetooth Monitoring
- Battery Monitoring
- Real-Time Clock
- FreeRTOS Integration
- OTA Firmware Updates
- Cloud Connectivity
- Mobile Application

---

## Learning Objectives

This project demonstrates:

- Embedded Software Development
- STM32 HAL Programming
- I2C Communication
- UART Communication
- Sensor Driver Development
- Object-Oriented Embedded Programming
- Modular Firmware Design
- Hardware Abstraction Layer Usage
- Real-Time Data Acquisition
- Professional Project Organization

---

## Author

**Umair Wanware**

Computer Science Student

Embedded Systems | Firmware Development | C++ | STM32 | PlatformIO

---

## License

This project is released under the MIT License.

---

## Preview

```
+--------------------------------+
|        Weather Monitor          |
|                                |
| Temp : 27.5 C                  |
| Hum  : 58 %                    |
| Press: 1008 hPa                |
| Trend: Rising                  |
+--------------------------------+
```

---

⭐ If you found this project useful, consider giving it a star.
