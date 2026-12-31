#include "config.h"
#include "game.h"

void setup()
{
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(LED_R, OUTPUT);
  
  pinMode(BUTTON_G, INPUT);
  pinMode(BUTTON_B, INPUT);
  pinMode(BUTTON_R, INPUT);
  
  //Opening up communication chanel
  Serial.begin(9600);
  randomSeed(analogRead(0));
  Serial.println("Setup Finished...");
  delay(1000);
}

void loop()
{
  game();
}
