#include <Arduino.h>
#include <DHT.h>
#include <HCSR04.h>
#include <TM1637Display.h>
#include "Adafruit_MCP9808.h"
#include <math.h>

#include <Wire.h>

// DHT11 HUMIDITY
const int dhtPin = 6;
const DHT humiditySensor(dhtPin, DHT11);

// HCSR04 ULTRASOUND
const int triggerPin = 7;
const int echoPin = 8;
const UltraSonicDistanceSensor distanceSensor(triggerPin, echoPin);
const int distanceMax = 30;

// TM1637
const int clockPin = 3;
const int dioPin = 2;
TM1637Display display(clockPin, dioPin);

// MCP9808 TEMPERATURE
// 0 : 0.5
// 1 : 0.25
// 2 : 0.125
// 3 : 0.0625
//SCL = A5
//SDA = A4
const int mcp9808Resolution = 3;
const Adafruit_MCP9808 temperatureSensor = Adafruit_MCP9808();

const unsigned long measureInterval = 1000;
const int loopNumber = 240; //1 minute

unsigned long lastMeasureTime = 0;
float distance = 0;
double temperature = 0.0;
float humidity = 0;
bool isOn = false;
int cpt = loopNumber;

void setup() {
  Serial.begin(9600);
  Serial.println("Initializing...");

  Serial.println("Initializing display...");
  display.setBrightness(0, true);
  display.showNumberDec(0000, true, 4, 0);

  delay(1000);

  display.clear();
  Serial.println("Display initialized");

  Serial.println("Initializing temperature sensor...");
  if (!temperatureSensor.begin(0x18)) {
    while(1);
  }
  temperatureSensor.setResolution(mcp9808Resolution);
  Serial.println("Temperature sensor initialized");

  Serial.println("Initializing humidity sensor...");
  humiditySensor.begin();
  Serial.println("Humidity sensor initialized");

  Serial.println("Ready");
  delay(250);
}

void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastMeasureTime >= measureInterval) {
    lastMeasureTime = currentTime;
    distance = distanceSensor.measureDistanceCm();

    if (distance < distanceMax && distance != -1) {
      isOn = !isOn;
      delay(200);
    }
  }

  if (isOn) {
    if (cpt == loopNumber) {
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
        
        cpt = 0;
      }
    } else {
      cpt++;
    }
  } else {
    display.clear();
  }
  delay(250);
}
