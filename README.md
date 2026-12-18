# IoT-Based Production Data Analytics Using ESP8266 and KiwisIoT

## About the Project

The **IoT-Based Production Data Analytics System** is an IoT project designed to monitor and analyze production activity using an ESP8266 NodeMCU and IR obstacle detection sensor.

The IR sensor detects products passing along a conveyor belt or production line. The ESP8266 processes the sensor signals, counts manufactured products, calculates production rate, and tracks hourly production output.

Using Wi-Fi connectivity, the ESP8266 sends the collected production information to the KiwisIoT platform, allowing users to monitor production statistics remotely through an online dashboard.

This project provides a simple and affordable solution for basic production monitoring and industrial data analytics.

## Features

- Automatic product detection and counting.
- Total production count monitoring.
- Production rate calculation in products per minute.
- Hourly production tracking.
- Production activity status monitoring.
- ESP8266-based data processing.
- Wireless data transmission through Wi-Fi.
- Cloud-based production monitoring using KiwisIoT.

## Hardware Components

- ESP8266 NodeMCU
- IR Obstacle Detection Sensor
- Connecting wires
- Suitable power supply
- Conveyor belt or production line setup

## Circuit Connections

### IR Obstacle Detection Sensor

| IR Sensor | ESP8266 NodeMCU |
|---|---|
| VCC | Suitable module supply |
| GND | GND |
| OUT | D5 |

Position the IR sensor near the production line so that it can reliably detect products passing through its detection area.

**Important:** Check the sensor output voltage before connecting it to the ESP8266. Its GPIO pins operate at 3.3V logic and are not 5V tolerant.

## KiwisIoT Dashboard

The project uses KiwisIoT to visualize production information and analytics.

The dashboard is configured with the following channels:

| Channel | Parameter | Data Type |
|---|---|---|
| 0 | Total Production Count | Numeric |
| 1 | Production Rate (Products/Minute) | Numeric |
| 2 | Hourly Production Count | Numeric |
| 3 | Production Status | String |

The ESP8266 periodically sends the collected information to the configured KiwisIoT channels through Wi-Fi.

## How It Works

The IR sensor detects products passing through its sensing area and generates a digital output signal.

The ESP8266 reads the sensor output and increases the total production count whenever a new product is detected. A debounce interval helps prevent repeated counting of the same product.

The system calculates production rate using the following formula:

**Production Rate = (Products Detected / Time Interval in Seconds) × 60**

It also maintains an hourly production counter to track the number of products detected during each one-hour monitoring period.

The production status changes to PRODUCTION ACTIVE when a product is detected within the configured activity timeout. Otherwise, the status changes to WAITING.

The ESP8266 sends the production count, production rate, hourly output, and production status to the KiwisIoT dashboard.

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- Wi-Fi connection

## Applications

- Manufacturing production-line monitoring.
- Conveyor belt product counting.
- Packaging and processing units.
- Small-scale industrial production monitoring.
- Warehouse automation demonstrations.
- Industrial IoT and production analytics learning projects.

## Future Improvements

- Add production target tracking.
- Integrate multiple IR sensors for different production stages.
- Add rejected-product counting.
- Store historical production data.
- Introduce daily and weekly production reports.
- Develop advanced production performance analytics.

## Disclaimer

This project is an educational IoT prototype. The IR sensor detects objects passing through its detection area but does not verify product quality, identify product types, or confirm successful manufacturing operations.

Counting accuracy depends on product spacing, sensor alignment, object surface characteristics, and conveyor speed. The production statistics are maintained in ESP8266 RAM and reset when the device restarts or loses power.

For industrial installations, use appropriately rated sensors, protected enclosures, and safe mounting arrangements. Follow proper machinery safety procedures.

## Project Tutorial

For the complete project tutorial, circuit connections, implementation procedure, and Arduino code, visit:

[IoT-Based Production Data Analytics Using KiwisIoT – Hackster.io](https://www.hackster.io/kirusokumar/iot-based-production-data-analytics-using-kiwisiot-f60d02)

## Useful KiwisIoT Links

- **KiwisIoT Website:** https://kiwisiot.in/
- **KiwisIoT Example Projects:** https://github.com/Kiwistron/KiwisIoT-Projects

The KiwisIoT library is included in the GitHub repository.

---

**Developed using ESP8266 and KiwisIoT.**

Thanks for checking out this project! Feel free to explore, learn, and build your own IoT-based production monitoring applications. 🚀