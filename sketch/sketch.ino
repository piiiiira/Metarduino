//SCL = A5
//SDA = A4

#include <Arduino.h>
#include <TM1637Display.h>
#include <DHT.h>
#include <HCSR04.h>
#include <Wire.h>
#include "Adafruit_MCP9808.h"

// TM1637
#define CLK 3
#define DIO 2

// DHT11
#define DHT_TYPE DHT11
#define DHT_PIN 6

// HCSR04
#define TRIGGER_PIN 7
#define ECHO_PIN 8

// MCP9808
// 0 : 0.5
// 1 : 0.25
// 2 : 0.125
// 3 : 0.0625
#define MCP9808_RESOLUTION 2

// LEDs
#define LED_GREEN 6
#define LED_ORANGE 5

// CONSTANT
#define DISTANCE_MAX 30
#define HUMIDITY_MAX 30

TM1637Display display(CLK, DIO);
DHT humiditySensor(DHT_PIN, DHT_TYPE);
UltraSonicDistanceSensor distanceSensor(TRIGGER_PIN, ECHO_PIN);
Adafruit_MCP9808 temperatureSensor = Adafruit_MCP9808();

float distance;

void setup() {
  delay(3000);

  if (!temperatureSensor.begin(0x18)) {
    while(1);
  }

  display.setBrightness(2, true);
  display.showNumberDec(8888);

  humiditySensor.begin();

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_ORANGE, OUTPUT);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_ORANGE, HIGH);

  Serial.begin(9600);
  Serial.println("done");

  delay(2000);

  display.clear();
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_ORANGE, LOW);
  temperatureSensor.setResolution(MCP9808_RESOLUTION);
  distance = 0;

  delay(250);
}

void loop() {
  Serial.println("loop");
  distance = distanceSensor.measureDistanceCm();
  if (distance < DISTANCE_MAX && distance != -1) {
    //TODO traitement
    temperatureSensor.wake();
    float temperature = temperatureSensor.readTempC();
    temperatureSensor.shutdown_wake(1);

    display.showNumberDec(temperature);
    Serial.println(temperature);

    //TODO traitement
    if (humiditySensor.readHumidity() > HUMIDITY_MAX) {
      digitalWrite(LED_ORANGE, HIGH);
      digitalWrite(LED_GREEN, LOW);
    } else {
      digitalWrite(LED_ORANGE, LOW);
      digitalWrite(LED_GREEN, HIGH);
    }

    delay(3000);
    display.clear();
    digitalWrite(LED_ORANGE, LOW);
    digitalWrite(LED_GREEN, LOW);    
  }

  delay(250);
}
