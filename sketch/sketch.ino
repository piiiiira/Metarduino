//SCL = A5
//SDA = A4

#include <Arduino.h>
#include <DHT.h>
#include <HCSR04.h>
#include "Adafruit_MCP9808.h"

// DHT11 HUMIDITY
#define DHT_TYPE DHT11
#define DHT_PIN 6

// HCSR04 ULTRASOUND
#define TRIGGER_PIN 7
#define ECHO_PIN 8

// MCP9808 TEMPERATURE
// 0 : 0.5
// 1 : 0.25
// 2 : 0.125
// 3 : 0.0625
#define MCP9808_RESOLUTION 2

// CONSTANT
#define DISTANCE_MAX 30
#define HUMIDITY_MAX 30

DHT humiditySensor(DHT_PIN, DHT_TYPE);
UltraSonicDistanceSensor distanceSensor(TRIGGER_PIN, ECHO_PIN);
Adafruit_MCP9808 temperatureSensor = Adafruit_MCP9808();

float distance;
float temperature;
float humidity;
bool isOn;

void setup() {
  delay(3000);

  if (!temperatureSensor.begin(0x18)) {
    while(1);
  }

  humiditySensor.begin();

  Serial.begin(9600);
  Serial.println("done");

  delay(2000);

  temperatureSensor.setResolution(MCP9808_RESOLUTION);

  distance = 0;
  isOn = false;
  temperature = -1;
  humidity = -1;

  delay(250);
}

void loop() {
  distance = distanceSensor.measureDistanceCm();

  if (distance < DISTANCE_MAX && distance != -1) {
    isOn = !isOn;
  }

  if (isOn) {
    temperatureSensor.wake();
    temperature = temperatureSensor.readTempC();
    temperatureSensor.shutdown_wake(1);
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    humidity = humiditySensor.readHumidity();
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }
  delay(250);
}
