
#ifndef HARDWARE_H
# define HARDWARE_H

  void turnOnLed(int pin);
  void turnOffLed(int pin);
  void blink(int pin, int wait);
  void startSignal();
  void gameOverSignal();
  void victorySignal();

#endif
