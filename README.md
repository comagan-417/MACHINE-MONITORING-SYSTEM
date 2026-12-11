# 🏭 ESP32-Based Machine Monitoring System

## 📌 Project Overview

The **Machine Monitoring System** is an ESP32-based embedded system designed to monitor machine operating temperature and provide temperature-based alert indications.

The system uses a DHT22 temperature sensor to continuously measure the surrounding temperature and stores the readings with timestamps on an SD card. An RFID module is integrated to identify authorized users or machine operators.

When an RFID card is scanned, the ESP32 retrieves temperature records from the previous 60 seconds and calculates the average temperature. Based on this average, the system activates a corresponding LED indicator and displays the temperature value on a MAX7219 dot matrix display.

This system provides a simple approach to machine temperature monitoring, data logging, identification, and visual alert generation.

## 🎯 Project Objectives

- Monitor machine temperature continuously.
- Identify operators using RFID cards.
- Record temperature readings with timestamps.
- Store historical temperature data on an SD card.
- Calculate average temperature over the previous 60 seconds.
- Generate alerts based on predefined temperature thresholds.
- Display average temperature using a MAX7219 dot matrix.
- Implement multiple peripheral interfaces using ESP32.

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| DHT22 | Temperature monitoring |
| MFRC522 RFID | Operator identification |
| MicroSD Card Module | Temperature data storage |
| MAX7219 Dot Matrix (4 modules) | Temperature display |
| 74HC595 Shift Register | LED control |
| Green LED | Normal temperature indication |
| Yellow LED | Moderate temperature indication |
| Red LED | High temperature indication |
| Jumper Wires | Hardware connections |

## 🔌 Pin Configuration

### 1. SPI Communication

The ESP32 uses SPI communication to interface with the RFID module, SD card, and MAX7219 display.

| SPI Signal | ESP32 GPIO |
|---|---|
| SCK | GPIO 18 |
| MISO | GPIO 19 |
| MOSI | GPIO 23 |

### 2. Peripheral Connections

| Component | ESP32 GPIO |
|---|---|
| DHT22 Data | GPIO 4 |
| RFID SDA / SS | GPIO 27 |
| RFID RST | GPIO 26 |
| SD Card CS | GPIO 13 |
| MAX7219 CS | GPIO 22 |

### 3. 74HC595 Shift Register

| Pin | ESP32 GPIO |
|---|---|
| DS (Data) | GPIO 25 |
| SHCP (Clock) | GPIO 32 |
| STCP (Latch) | GPIO 33 |

## ⚙️ Working Principle

### Step 1: Machine Temperature Monitoring

- The DHT22 sensor measures the surrounding temperature.
- Temperature readings are collected every 2.5 seconds.
- The ESP32 processes the readings and displays them in the Serial Monitor.

### Step 2: Temperature Data Logging

- The ESP32 stores temperature readings in a CSV file named `temperature.csv`.
- Each record contains a timestamp and temperature value.
- The SD card provides storage for historical temperature readings.

**CSV Data Format:**

```csv
Timestamp,Temperature
2,28.5
5,29.0
7,30.5
10,31.0
```

### Step 3: RFID-Based Identification

- The MFRC522 RFID reader continuously checks for RFID cards.
- When a card is detected, its unique identification number (UID) is extracted.
- The UID is displayed in the Serial Monitor.

### Step 4: Average Temperature Calculation

When an RFID card is scanned:

1. The ESP32 reads the temperature records from the SD card.
2. It selects readings recorded during the previous 60 seconds.
3. It calculates the average temperature.

The average temperature is calculated using:

\[
T_{avg}=\frac{\sum_{i=1}^{n}T_i}{n}
\]

Where:

- \(T_{avg}\) = Average temperature.
- \(T_i\) = Individual temperature readings.
- \(n\) = Number of valid readings.

### Step 5: Temperature-Based Alert System

The system activates LEDs according to the calculated average temperature.

| Average Temperature | Indication |
|---|---|
| Below 35°C | 🟢 Green LED |
| 35°C to 40°C | 🟡 Yellow LED |
| Above 40°C | 🔴 Red LED |

The 74HC595 shift register controls the LED outputs.

### Step 6: MAX7219 Display

The MAX7219 dot matrix displays only the calculated average temperature.

**Example Output:**

```text
36.5
```

The display uses a static presentation without scrolling effects.

## 🔄 System Architecture

```text
              ESP32
                |
     -------------------------
     |          |            |
   DHT22      RFID         SPI Bus
     |          |            |
 Temperature  Card       -----------
 Monitoring   UID        |    |    |
                        SD   MAX  RFID
                       Card 7219
                         |
                    CSV Storage
                         |
                 Average Temperature
                         |
                      74HC595
                         |
                -----------------
                |       |       |
              Green   Yellow   Red
               LED     LED     LED
```

## 📚 Software Requirements

- Arduino IDE
- ESP32 Board Package
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- MFRC522 Library
- MD_Parola Library
- MD_MAX72XX Library
- SD Library
- SPI Library

## 🌟 Key Features

- Real-time machine temperature monitoring.
- RFID-based operator identification.
- Automatic temperature data logging.
- Timestamp-based data retrieval.
- Previous 60-second average temperature calculation.
- Three-level temperature alert indication.
- Static temperature visualization using MAX7219.
- SPI-based multi-peripheral communication.
- Shift-register-based LED control.

## 🚀 Future Enhancements

- Integrate Wi-Fi for remote machine monitoring.
- Develop a web-based monitoring dashboard.
- Add buzzer-based temperature alerts.
- Implement machine shutdown control during critical temperature conditions.
- Add historical temperature graphs.
- Store operator identification alongside temperature records.
- Implement predictive maintenance using historical temperature data.

## 🏷️ Technologies Used

**Embedded Systems | ESP32 | DHT22 | RFID | SPI Communication | SD Card Data Logging | MAX7219 | 74HC595 | Arduino IDE**

## 👨‍💻 Project Domain

Industrial Automation | Machine Monitoring | Embedded Systems | IoT

---

*Developed using ESP32 to demonstrate temperature monitoring, RFID identification, data logging, and automated visual alert generation for machine monitoring applications.*
