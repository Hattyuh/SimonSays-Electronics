#include <Arduino.h>
#include "hardware.h"
#include "config.h"

void turnOnLed(int pin) {
  digitalWrite(pin, HIGH);
}

void turnOffLed(int pin) {
  digitalWrite(pin, LOW);
}

void blink(int pin, int wait) {
  turnOnLed(pin);
  delay(wait);
  turnOffLed(pin);
  delay(wait);
}

void startSignal() {
  for (int i = 0; i < 3; i++) {
    turnOnLed(LED_G);
    turnOnLed(LED_B);
    turnOnLed(LED_R);
    delay(500);
    turnOffLed(LED_G);
    turnOffLed(LED_B);
    turnOffLed(LED_R);
    delay(250);
  }
}

void victorySignal() {
  for (int i = 0; i < 3; i++)
  	blink(LED_G, 250);
}

void gameOverSignal() {
  for (int i = 0; i < 3; i++)
  	blink(LED_R, 250);
}
