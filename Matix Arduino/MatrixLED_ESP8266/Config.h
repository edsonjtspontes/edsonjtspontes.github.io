#ifndef CONFIG_H
#define CONFIG_H

#include <Adafruit_NeoPixel.h>
#include <ESP8266WebServer.h>
#include <WiFiManager.h>

// Hardware Constants
#define LED_PIN       D2
#define LED_COUNT     64
#define MATRIX_WIDTH  8

// Global Objects
extern Adafruit_NeoPixel matrix;
extern ESP8266WebServer server;
extern WiFiManager wifiManager;

// Global State Variables
extern int currentEffect;
extern uint8_t brightness;
extern int animationSpeed;
extern bool autoMode; 
extern int rotation; 

// Clock Settings
extern int timezoneOffset; 
extern bool is12hFormat;
extern bool showWeekday; 
extern int clockStyle; 
extern uint32_t clockColor1;
extern uint32_t clockColor2;

// Custom Animation Data
extern uint32_t customFrames[10][64];
extern uint8_t frameCount; 
extern uint8_t currentFrameIndex;
extern bool isPlayingCustom;

// Colors
extern uint32_t RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, BLACK;

#endif
