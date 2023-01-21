#include <Arduino.h>
#include <TM1637Display.h>


// TM1637
#define CLK 2
#define DIO 3

// LEDs
#define LED_GREEN 6
#define LED_ORANGE 5

// PWM 
#define ON_GREEN 255
#define ON_ORANGE 25


TM1637Display display(CLK, DIO);

void setup() {
  delay(500);
  display.setBrightness(7, true);
  display.showNumberDec(8888);
  delay(2000);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_ORANGE, OUTPUT);

  analogWrite(LED_GREEN, ON_GREEN);
  analogWrite(LED_ORANGE, ON_ORANGE);
}

void loop() {
  display.showNumberDec(1234);
}
