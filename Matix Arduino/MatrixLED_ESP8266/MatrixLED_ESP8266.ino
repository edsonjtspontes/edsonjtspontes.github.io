/*
 * ======================================================================================
 * PROJECT: Matrix LED IoT Controller
 * VERSION: 9.4 (Modularized)
 * 
 * STRUCTURE:
 * - Config.h: Globals and Constants
 * - Effects.cpp: Animation Logic
 * - WebHandler.cpp: WiFi and Server Logic
 * ======================================================================================
 */

#include "Config.h"
#include "Effects.h"
#include "WebHandler.h"
#include <ArduinoOTA.h>
#include <LittleFS.h>

// ==========================================
// GLOBAL INSTANTIATION
// ==========================================
Adafruit_NeoPixel matrix(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
ESP8266WebServer server(80);
WiFiManager wifiManager;

// State Variables
int currentEffect = 0;
uint8_t brightness = 50;
int animationSpeed = 80;
bool autoMode = true; 
int rotation = 0; 
int timezoneOffset = -7; 
bool is12hFormat = false;
bool showWeekday = false;
int clockStyle = 0; 
uint32_t clockColor1;
uint32_t clockColor2;

// Custom Anim
uint32_t customFrames[10][64];
uint8_t frameCount = 0; 
uint8_t currentFrameIndex = 0;
bool isPlayingCustom = false;

// Colors
uint32_t RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, BLACK;

const char WIFI_CSS[] = R"(<style>body{background:#0f172a;color:#f8fafc;font-family:sans-serif;}h1{color:#38bdf8;}button{background:#6366f1;border:none;border-radius:8px;color:#fff;padding:12px;font-weight:bold;}input{border-radius:6px;border:1px solid #475569;padding:8px;background:#1e293b;color:#fff;}div{border-radius:12px;background:#1e293b;border:1px solid #334155;padding:15px;}</style>)";

void setup() {
  Serial.begin(115200); 
  LittleFS.begin();

  // LED Setup
  matrix.begin();
  RED=matrix.Color(255,0,0); GREEN=matrix.Color(0,255,0); BLUE=matrix.Color(0,0,255);
  YELLOW=matrix.Color(255,255,0); CYAN=matrix.Color(0,255,255); MAGENTA=matrix.Color(255,0,255);
  WHITE=matrix.Color(255,255,255); BLACK=0; 
  clockColor1 = CYAN; clockColor2 = MAGENTA;
  matrix.setBrightness(brightness); 
  matrix.show();

  // WiFi Setup
  wifiManager.setCustomHeadElement(WIFI_CSS); 
  wifiManager.autoConnect("Matrix-Setup");

  // Server & OTA
  ArduinoOTA.begin(); 
  configTime(timezoneOffset * 3600, 0, "pool.ntp.org");
  
  setupServerRoutes(); // From WebHandler.cpp
  server.begin();
}

void loop() {
  server.handleClient(); 
  ArduinoOTA.handle(); 
  runEffectLogic(); // From Effects.cpp
}
