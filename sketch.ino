
#include <SPI.h>
#include <SD.h>
#include <MFRC522.h>
#include <DHT.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <math.h>

// MAX7219 Configuration
#define HARDWARE_TYPE MD_MAX72XX::PAROLA_HW
#define MAX_DEVICES 4

// DHT22 Configuration
#define tempdata 4
#define DHTTYPE DHT22

// RFID Pins
#define rfidsda 27
#define rfidrst 26

// SD Card
#define sdcs 13

// MAX7219 CS
#define matrixcs 22

// SPI Pins
#define spisck 18
#define spimiso 19
#define spimosi 23

// 74HC595 Pins
#define srds 25
#define srshcp 32
#define srstcp 33

// Objects
MFRC522 rfid(rfidsda, rfidrst);
DHT dht(tempdata, DHTTYPE);

MD_Parola matrix(HARDWARE_TYPE, matrixcs, MAX_DEVICES);

// Variables
unsigned long prevtime = 0;
const unsigned long interval = 2500;

bool sdReady = false;

// LED Control
void setLED(byte value) {

  digitalWrite(srstcp, LOW);

  shiftOut(srds, srshcp, MSBFIRST, value);

  digitalWrite(srstcp, HIGH);
}

// Static Temperature Display
void showTemperature(float value) {

  String message = String(value, 1);

  matrix.displayClear();

  matrix.displayText(
    message.c_str(),
    PA_CENTER,
    0,
    0,
    PA_PRINT,
    PA_NO_EFFECT
  );

  while (!matrix.displayAnimate()) {
    delay(1);
  }

  matrix.displayReset();
}

// Setup
void setup() {

  Serial.begin(9600);

  // Chip Select Pins
  pinMode(sdcs, OUTPUT);
  pinMode(matrixcs, OUTPUT);
  pinMode(rfidsda, OUTPUT);

  digitalWrite(sdcs, HIGH);
  digitalWrite(matrixcs, HIGH);
  digitalWrite(rfidsda, HIGH);

  // 74HC595 Pins
  pinMode(srds, OUTPUT);
  pinMode(srshcp, OUTPUT);
  pinMode(srstcp, OUTPUT);

  setLED(0);

  // SPI Initialization
  SPI.begin(spisck, spimiso, spimosi);

  // DHT22 Initialization
  dht.begin();

  Serial.println("DHT22 initialized!");

  // SD Card Initialization
  if (!SD.begin(sdcs, SPI)) {

    Serial.println("SD Card initialization failed!");

  } else {

    sdReady = true;

    Serial.println("SD Card initialized successfully!");

    File file = SD.open("/temperature.csv", FILE_APPEND);

    if (file) {
      file.close();
      Serial.println("Temperature file ready!");
    }
  }

  // RFID Initialization
  rfid.PCD_Init();

  Serial.println("RFID Reader initialized!");

  // MAX7219 Initialization
  matrix.begin();

  matrix.setIntensity(5);

  matrix.displayClear();

  Serial.println("MAX7219 initialized!");

  Serial.println("System Ready!");
}

// Main Loop
void loop() {

  unsigned long currenttime = millis();

  // --------------------------------
  // TEMPERATURE MONITORING
  // --------------------------------

  if (currenttime - prevtime >= interval) {

    prevtime = currenttime;

    float temperature = dht.readTemperature();

    if (!isnan(temperature)) {

      Serial.print("Temperature: ");
      Serial.println(temperature);

      if (sdReady) {

        File file = SD.open("/temperature.csv", FILE_APPEND);

        if (file) {

          file.print(millis() / 1000);
          file.print(",");
          file.println(temperature);

          file.close();

          Serial.println("Temperature saved!");

        } else {

          Serial.println("SD write failed!");

        }
      }

    } else {

      Serial.println("DHT22 Sensor Error!");

    }
  }

  // --------------------------------
  // RFID CARD SCANNING
  // --------------------------------

  if (rfid.PICC_IsNewCardPresent() &&
      rfid.PICC_ReadCardSerial()) {

    String cardUID = "";

    for (byte i = 0; i < rfid.uid.size; i++) {

      if (rfid.uid.uidByte[i] < 0x10) {
        cardUID += "0";
      }

      cardUID += String(rfid.uid.uidByte[i], HEX);
    }

    cardUID.toUpperCase();

    Serial.print("Card UID: ");
    Serial.println(cardUID);

    // --------------------------------
    // AVERAGE TEMPERATURE CALCULATION
    // --------------------------------

    float totalTemp = 0;

    int count = 0;

    unsigned long currentSeconds = millis() / 1000;

    unsigned long startTime =
      (currentSeconds >= 60) ?
      currentSeconds - 60 : 0;

    if (sdReady) {

      File file = SD.open("/temperature.csv", FILE_READ);

      if (file) {

        while (file.available()) {

          String line = file.readStringUntil('\n');

          int commaIndex = line.indexOf(',');

          if (commaIndex != -1) {

            unsigned long timestamp =
              line.substring(0, commaIndex).toInt();

            float savedTemp =
              line.substring(commaIndex + 1).toFloat();

            if (timestamp >= startTime &&
                timestamp <= currentSeconds) {

              totalTemp += savedTemp;

              count++;
            }
          }
        }

        file.close();

        // --------------------------------
        // DISPLAY AND LED CONTROL
        // --------------------------------

        if (count > 0) {

          float averageTemp = totalTemp / count;

          Serial.print("Average Temperature: ");
          Serial.println(averageTemp);

          // Display ONLY average temperature
          showTemperature(averageTemp);

          // Green LED
          if (averageTemp < 35) {

            setLED(1);

            Serial.println("GREEN LED ON");

          }

          // Yellow LED
          else if (averageTemp <= 40) {

            setLED(2);

            Serial.println("YELLOW LED ON");

          }

          // Red LED
          else {

            setLED(4);

            Serial.println("RED LED ON");

          }

        } else {

          Serial.println("No temperature data available!");

          matrix.displayClear();

          setLED(0);
        }

      } else {

        Serial.println("Unable to open SD file!");

      }

    } else {

      Serial.println("SD Card unavailable!");

    }

    // Stop RFID Communication
    rfid.PICC_HaltA();

    rfid.PCD_StopCrypto1();
  }
}
