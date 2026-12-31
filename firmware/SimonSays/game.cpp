#include <Arduino.h>
#include "game.h"
#include "config.h"
#include "hardware.h"

static int recordPress();

void game() {
  bool game_over = false;
  int sequence[MAXLEVEL] = {};
  int level = 0;

  startSignal();
  while (!game_over && level < MAXLEVEL) {  
    // Show state
    delay(500);
    int randomColor = random(2, 5);
    sequence[level] = randomColor;
    int i = -1;
    while (++i <= level)
      blink(sequence[i], 500);

    // Input state
    int j = -1;
    while (++j <= level) {
      int pressedButton = recordPress();
      if (pressedButton - 3 != sequence[j]) {
        game_over = true;
        break;
      }
    }
    level++;
  }

  // Result state
  if (!game_over)
    victorySignal();
  else
    gameOverSignal();
}

static int recordPress()
{
  int pressedButton = 0;
  while (pressedButton == 0) {
  	if (digitalRead(BUTTON_G) == HIGH)
      pressedButton = BUTTON_G;
    else if (digitalRead(BUTTON_B) == HIGH) 
      pressedButton = BUTTON_B;
    else if (digitalRead(BUTTON_R) == HIGH) 
      pressedButton = BUTTON_R;
  }
  turnOnLed(pressedButton - 3);
  delay(500);
  while (digitalRead(pressedButton) == HIGH)
  {
    //waiting for button release
  }
  turnOffLed(pressedButton - 3);
  return pressedButton;
}
