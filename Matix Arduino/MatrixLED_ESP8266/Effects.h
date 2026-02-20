#ifndef EFFECTS_H
#define EFFECTS_H

#include <Arduino.h>
#include "Config.h"

// Helper Functions
int getPixelIndex(int x, int y);
String getFullClockString();
int getCharIndex(char c);

// Main Effect Logic
void runEffectLogic();

// Effect Functions
void drawSequentialClock();
void drawScrollClockLeft();
void drawScrollClockUp();
void effectScanner();
void effectRain();
void effectSpiral();
void effectFire();
void effectPlasma();
void effectBounce();
void drawDice();
void effectSparkle();
void effectFade();

// Custom Animation Functions
void playCustomFrame();
void loadAnimationByName(String name);

#endif
