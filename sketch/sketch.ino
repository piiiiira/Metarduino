#include <Arduino.h>
#include <DHT.h>
#include <HCSR04.h>
#include <TM1637Display.h>
#include "Adafruit_MCP9808.h"
#include <FastLED.h>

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
const uint8_t SCREEN_BRIGHTNESS = 0;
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

// LEDS STRIP
const int NUM_LEDS = 10;
const int DATA_PIN = 12;
const uint8_t LED_BRIGHTNESS = 1; 
CRGB leds[NUM_LEDS];

const unsigned long MEASURE_INTERVAL = 2000;
const int LOOP_NUMBER = 240; //1 minute

unsigned long lastMeasureTime = 0;
bool isOn = false;
bool ledsNeedUpdate = true;
int cpt = 0;

void setup() {
  if (!temperatureSensor.begin(0x18)) {
    while(1);
  }
  temperatureSensor.setResolution(MCP9808_RESOLUTION);

  humiditySensor.begin();

  display.setBrightness(SCREEN_BRIGHTNESS, true);
  display.showNumberDec(0000, true, 4, 0);
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  FastLED.setBrightness(LED_BRIGHTNESS);

  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::Red;
  }
  FastLED.show();

  delay(1000);

  display.clear();
  FastLED.showColor(CRGB::Black);

  delay(250);
}

void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastMeasureTime >= MEASURE_INTERVAL) {
    lastMeasureTime = currentTime;
    
    float distance = distanceSensor.measureDistanceCm();
    if (distance < DISTANCE_MAX && distance != -1) {
      Serial.println("la");
      isOn = !isOn;
    }
  }

  if (isOn) {
    if (cpt % LOOP_NUMBER == 0) {
      temperatureSensor.wake();
      float temperature = temperatureSensor.readTempC();
      temperatureSensor.shutdown_wake(1);

      float humidity = humiditySensor.readHumidity();

      if (isnan(temperature)) {
        display.showNumberDec(8888);
      } else {
        displayTemperature(temperature);
      } 

      if (isnan(humidity)) {
        FastLED.showColor(CRGB::Red);
      } else {
        displayHumidity(humidity);
      }
    } 
    cpt++;
  } else {
    cpt = 0;
    display.clear();
    FastLED.showColor(CRGB::Black);
  }

  delay(250);
}

void displayHumidity(float humidity) {
  int humidityDisplayed = (int)(round(humidity / 10));

  CRGB color = getColorForHumidity(humidityDisplayed);

  for (int i = 0; i < NUM_LEDS; i++) {
    if (i < humidityDisplayed) {
      leds[i] = color;
    } else {
      leds[i] = CRGB::Black;
    }
  }

  FastLED.show();
}

CRGB getColorForHumidity(float humidity) {
  if (humidity <= 2) {
    return CRGB::Red;
  } else if (humidity <= 4) {
    return CRGB::Yellow;
  } else if (humidity <= 6) {
    return CRGB::Green;
  } else if (humidity <= 8) {
    return CRGB::White;
  } else {
    return CRGB::Blue;
  }
}

void displayTemperature(float temperature) {
  display.showNumberDecEx((int)(round(temperature * 10)), 0b01000000, true, 3, 0);
  display.showNumberHexEx(0xC, 0b00000001, true, 1, 3);
}
