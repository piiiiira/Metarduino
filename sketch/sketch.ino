#include <Arduino.h>
#include <TM1637Display.h>
#include <DHT.h>
#include <HCSR04.h>

// TM1637
#define CLK 2
#define DIO 3

// DHT11
#define DHT_TYPE DHT11
#define DHT_PIN 7

// HCSR04
#define TRIGGER_PIN 12
#define ECHO_PIN 13 

// LEDs
#define LED_GREEN 6
#define LED_ORANGE 5

// PWM 
#define ON_GREEN 255
#define ON_ORANGE 25
#define OFF 0

// CONSTANT
#define DISTANCE_MAX 30
#define HUMIDITY_MAX 30


TM1637Display display(CLK, DIO);
DHT sensor(DHT_PIN, DHT_TYPE);
UltraSonicDistanceSensor sonic(TRIGGER_PIN, ECHO_PIN);

void setup() {
  delay(250);

  display.setBrightness(7, true);
  display.showNumberDec(8888);

  sensor.begin();

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_ORANGE, OUTPUT);
  analogWrite(LED_GREEN, ON_GREEN);
  analogWrite(LED_ORANGE, ON_ORANGE);

  delay(2000);

  display.clear();
  analogWrite(LED_GREEN, OFF);
  analogWrite(LED_ORANGE, OFF);

  delay(250);
}

void loop() {
  if (sonic.measureDistanceCm() < DISTANCE_MAX) {
    display.showNumberDec((int) sensor.readTemperature());

    if (sensor.readHumidity() > HUMIDITY_MAX) {
      analogWrite(LED_ORANGE, ON_ORANGE);
      analogWrite(LED_GREEN, OFF);
    } else {
      analogWrite(LED_ORANGE, OFF);
      analogWrite(LED_GREEN, ON_GREEN);
    }

    delay(3000);
    display.clear();
    analogWrite(LED_ORANGE, OFF);
    analogWrite(LED_GREEN, OFF);    
  }

  delay(250);
}
