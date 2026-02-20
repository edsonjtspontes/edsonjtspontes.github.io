#include "WebHandler.h"
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "Effects.h"

void setupServerRoutes() {
  // Serve static files from LittleFS
  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/style.css", LittleFS, "/style.css");
  server.serveStatic("/script.js", LittleFS, "/script.js");
  
  // API Endpoints
  server.on("/api/effect", HTTP_POST, [](){ 
    StaticJsonDocument<200> d; deserializeJson(d,server.arg("plain")); 
    currentEffect=d["effect"]; autoMode=false; isPlayingCustom=false; 
    server.send(200,"application/json","{}"); 
  });
  
  server.on("/api/brightness", HTTP_POST, [](){ 
    StaticJsonDocument<200> d; deserializeJson(d,server.arg("plain")); 
    brightness=d["brightness"]; matrix.setBrightness(brightness); matrix.show(); 
    server.send(200,"application/json","{}"); 
  });
  
  server.on("/api/speed", HTTP_POST, [](){ 
    StaticJsonDocument<200> d; deserializeJson(d,server.arg("plain")); 
    animationSpeed=d["speed"]; 
    server.send(200,"application/json","{}"); 
  });
  
  server.on("/api/rotation", HTTP_POST, [](){ 
    StaticJsonDocument<200> d; deserializeJson(d,server.arg("plain")); 
    rotation=d["rotation"]; matrix.clear(); matrix.show(); 
    server.send(200,"application/json","{}"); 
  });
  
  server.on("/api/auto", HTTP_POST, [](){ 
    autoMode=!autoMode; 
    server.send(200,"application/json","{}"); 
  });
  
  server.on("/api/clock-settings", HTTP_POST, [](){ 
    StaticJsonDocument<500> d; deserializeJson(d, server.arg("plain"));
    float tz = d["timezone"]; timezoneOffset=(int)tz;
    is12hFormat = d["format12h"];
    clockStyle = d["style"]; 
    showWeekday = d["weekday"]; 
    if(d.containsKey("c1")) { String hex = d["c1"]; clockColor1 = strtol(&hex[1], NULL, 16); }
    if(d.containsKey("c2")) { String hex = d["c2"]; clockColor2 = strtol(&hex[1], NULL, 16); }
    configTime(timezoneOffset * 3600, 0, "pool.ntp.org");
    server.send(200, "application/json", "{}");
  });

  server.on("/api/save-anim", HTTP_POST, [](){
     DynamicJsonDocument doc(12000); deserializeJson(doc, server.arg("plain"));
     String name = doc["name"]; File f = LittleFS.open("/" + name + ".json", "w");
     if(f) { serializeJson(doc["frames"], f); f.close(); server.send(200, "application/json", "{}"); }
     else server.send(500, "application/json", "{}");
  });
  
  server.on("/api/list-anims", HTTP_GET, [](){
     Dir dir = LittleFS.openDir("/"); DynamicJsonDocument doc(4096); JsonArray arr = doc.to<JsonArray>();
     while(dir.next()) {
       if(dir.fileName().endsWith(".json")) {
         String n = dir.fileName();
         if(n.startsWith("/")) n = n.substring(1);
         n.replace(".json","");
         arr.add(n);
       }
     }
     String res; serializeJson(arr, res); server.send(200, "application/json", res);
  });
  
  server.on("/api/play-saved", HTTP_POST, [](){
     StaticJsonDocument<200> doc; deserializeJson(doc, server.arg("plain")); 
     loadAnimationByName(doc["name"]); 
     server.send(200,"application/json","{}");
  });
  
  server.on("/api/preview-anim", HTTP_POST, [](){
     DynamicJsonDocument doc(12000); deserializeJson(doc, server.arg("plain"));
     JsonArray frames = doc["frames"]; frameCount=0;
     for(JsonArray f : frames) { for(int i=0;i<64;i++) { const char* h=f[i]; customFrames[frameCount][i]=strtol(&h[1],NULL,16); } frameCount++; }
     isPlayingCustom=true; autoMode=false; currentEffect=99; 
     server.send(200, "application/json", "{}");
  });
  
  server.on("/api/reset-wifi", HTTP_POST, [](){ 
    server.send(200,"application/json","{}"); 
    delay(500); wifiManager.resetSettings(); ESP.restart(); 
  });
}
