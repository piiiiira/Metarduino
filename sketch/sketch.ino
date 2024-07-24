#include <Arduino.h>
#include <DHT.h>
#include <HCSR04.h>
#include <TM1637Display.h>
#include "Adafruit_MCP9808.h"
#include <math.h>

#include <Wire.h>

// DHT11 HUMIDITY
const int DHT_PIN = 6;
const DHT humiditySensor(DHT_PIN, DHT11);

// HCSR04 ULTRASOUND
const int TRIGGER_PIN = 7;
const int ECHO_PIN = 8;
const UltraSonicDistanceSensor distanceSensor(TRIGGER_PIN, ECHO_PIN);
const int DISTANCE_MAX = 30;

// TM1637
const int CLOCK_PIN = 3;
const int DIO_PIN = 2;
TM1637Display display(CLOCK_PIN, DIO_PIN);

// MCP9808 TEMPERATURE
// 0 : 0.5
// 1 : 0.25
// 2 : 0.125
// 3 : 0.0625
//SCL = A5
//SDA = A4
const int MCP9808_RESOLUTION = 3;
const Adafruit_MCP9808 temperatureSensor = Adafruit_MCP9808();

const unsigned long MEASURE_INTERVAL = 1000;
const int LOOP_NUMBER = 240; //1 minute

unsigned long lastMeasureTime = 0;
float distance = 0;
float temperature = 0;
float humidity = 0;
bool isOn = false;
int cpt = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Initializing...");

  Serial.println("Initializing temperature sensor...");
  if (!temperatureSensor.begin(0x18)) {
    Serial.println("Temperature sensor initialization failed!");
    while(1);
  }
  temperatureSensor.setResolution(MCP9808_RESOLUTION);
  Serial.println("Temperature sensor initialized");

  Serial.println("Initializing humidity sensor...");
  humiditySensor.begin();
  Serial.println("Humidity sensor initialized");

  Serial.println("Initializing display...");
  display.setBrightness(0, true);
  display.showNumberDec(0000, true, 4, 0);

  delay(1000);

  display.clear();
  Serial.println("Display initialized");

  Serial.println("Ready");
  delay(250);
}

void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastMeasureTime >= MEASURE_INTERVAL) {
    lastMeasureTime = currentTime;
    
    distance = distanceSensor.measureDistanceCm();
    if (distance < DISTANCE_MAX && distance != -1) {
      isOn = !isOn;
    }
  }

  if (isOn) {
    if (cpt % LOOP_NUMBER == 0) {
      temperatureSensor.wake();
      temperature = temperatureSensor.readTempC();
      temperatureSensor.shutdown_wake(1);

      if (isnan(temperature)) {
        display.showNumberDec(8888);
      } else {
        int temperatureDisplayed = (int)(round(temperature * 10));

        display.showNumberDecEx(temperatureDisplayed, 0b01000000, true, 3, 0);
        display.showNumberHexEx(0xC, 0b00000001, true, 1, 3);

        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.println(" C");

        humidity = humiditySensor.readHumidity();

        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
      }
    } 
    cpt++;
  } else {
    display.clear();

    if (cpt != 0) {
      cpt = 0;
    }
  }
  delay(250);
}
