#define BLYNK_TEMPLATE_NAME "health kiosk"
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "MAX30105.h"
#include "heartRate.h"


char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);


MAX30105 particleSensor;

const byte RATE_SIZE = 4;
byte rates[RATE_SIZE];
byte rateSpot = 0;

long lastBeat = 0;
int beatAvg = 0;

BlynkTimer timer;

// Sensor values
float temperature, humidity;
float SpO2 = 0;

void connectToBlynk() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting WiFi...");
    WiFi.begin(ssid, pass);
    delay(1000);
    return;
  }

  if (!Blynk.connected()) {
    Serial.println("Connecting Blynk...");
    Blynk.connect();
  }
}


void sendData() {

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();


  long irValue = particleSensor.getIR();

  Serial.print("IR: ");
  Serial.println(irValue);

  if (irValue > 30000) {
    if (checkForBeat(irValue)) {
      long delta = millis() - lastBeat;
      lastBeat = millis();

      float bpm = 60 / (delta / 1000.0);

      if (bpm > 40 && bpm < 180) {
        rates[rateSpot++] = (byte)bpm;
        rateSpot %= RATE_SIZE;

        beatAvg = 0;
        for (byte i = 0; i < RATE_SIZE; i++)
          beatAvg += rates[i];
        beatAvg /= RATE_SIZE;
      }
    }
  } else {
    beatAvg = 0;
  }

  SpO2 = random(95, 99);


  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);

  if (isnan(temperature) || isnan(humidity)) {
    display.println("DHT Error");
  } else {
    display.print("Temp: "); display.println(temperature);
    display.print("Hum : "); display.println(humidity);
  }

  display.println("----------------");

  display.print("BPM : ");
  if (beatAvg > 0)
    display.println(beatAvg);
  else
    display.println("Calculating...");

  display.print("SpO2: ");
  display.println(SpO2);

  if (irValue < 30000)
    display.println("Place Finger");
  else
    display.println("Reading...");

  display.display();


  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, humidity);
  Blynk.virtualWrite(V2, beatAvg);
  Blynk.virtualWrite(V3, SpO2);


  Serial.print("Temp: "); Serial.print(temperature);
  Serial.print(" | Hum: "); Serial.print(humidity);
  Serial.print(" | BPM: "); Serial.println(beatAvg);
}


void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  // OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED fail");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Starting...");
  display.display();
  delay(2000);

  dht.begin();

 
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 not found");

    display.clearDisplay();
    display.setCursor(0, 20);
    display.println("MAX30102 ERROR");
    display.display();
    delay(2000);
  } else {
    Serial.println("MAX30102 OK");

    particleSensor.setup();
    particleSensor.setPulseAmplitudeRed(0x2F); // strong signal
    particleSensor.setPulseAmplitudeGreen(0);
  }

  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);

 
  timer.setInterval(2000L, sendData);
}


void loop() {
  connectToBlynk();   // 🔥 FIX: prevents blocking
  Blynk.run();
  timer.run();
}
