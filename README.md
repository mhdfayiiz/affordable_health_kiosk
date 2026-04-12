# Affordable Health Screening Kiosk

A low-cost health monitoring device built with ESP32 that measures SpO2, heart rate, and room temperature/humidity, and sends the readings to the Blynk app in real time. Built as a mini project in my second year of ECE.

---

## What it does

- Measures **SpO2 and heart rate** using the MAX30102 pulse oximeter sensor
- Reads **room temperature and humidity** using the DHT11 sensor
- Shows all readings on an **SSD1306 OLED display** (I2C)
- Sends data to the **Blynk app** over Wi-Fi so readings can be monitored remotely on a phone

The idea was to see if something useful for basic health screening could be built cheaply — the total component cost for this came to under ₹800.

---

## Components used

- ESP32 Dev Board — Microcontroller with built-in Wi-Fi
- MAX30102 — SpO2 and heart rate sensing
- DHT11 — Temperature and humidity
- SSD1306 OLED (128x64, I2C) — Local display
- Blynk IoT (free plan) — Remote monitoring via phone

---

## Circuit connections

**MAX30102 → ESP32**
- VCC → 3.3V
- GND → GND
- SDA → GPIO 21
- SCL → GPIO 22

**DHT11 → ESP32**
- VCC → 3.3V
- GND → GND
- DATA → GPIO 4

**SSD1306 OLED → ESP32**
- VCC → 3.3V
- GND → GND
- SDA → GPIO 21 (shared I2C bus)
- SCL → GPIO 22 (shared I2C bus)

---

## Libraries

- `MAX30105` (SparkFun) — for MAX30102 sensor
- `heartRate.h` — bundled with the SparkFun library
- `DHT sensor library` (Adafruit)
- `Adafruit_SSD1306` and `Adafruit_GFX`
- `BlynkSimpleEsp32`

---

## Setup

1. Install the libraries listed above through the Arduino Library Manager
2. Create a free account on [Blynk](https://blynk.io) and set up a new template with four datastreams (V0–V3)
3. In the code, fill in your Wi-Fi credentials and Blynk auth token:

```cpp
#define BLYNK_AUTH_TOKEN "your_token_here"
char ssid[] = "your_wifi_ssid";
char pass[] = "your_wifi_password";
```

4. Flash the code to your ESP32 and open the Blynk app — readings should start coming in within a few seconds

---

## Blynk virtual pins

- V0 — Heart rate (BPM)
- V1 — SpO2 (%)
- V2 — Temperature (°C)
- V3 — Humidity (%)

---

## Known limitations

- DHT11 has ±2°C accuracy which isn't great for clinical use — DHT22 would be better
- MAX30102 readings are affected by finger placement and motion; results can be noisy
- Blynk free plan has some limits on data update frequency
- No persistent data storage — readings are lost if the device resets

---

## What I learned

This was my first time combining multiple I2C devices on one bus and getting them to work without conflicts. Figuring out the Blynk datastream setup and getting the OLED to display live updating values took most of the debugging time. Overall a good intro to IoT-style embedded projects.

---

## Project by

Fayiz — Second Year ECE, TKM College of Engineering, Kollam  
GitHub: [@mhdfayiiz](https://github.com/mhdfayiiz)
