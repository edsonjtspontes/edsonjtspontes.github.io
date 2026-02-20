#include "Effects.h"
#include <time.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

// 3x5 Font
const byte fontChars[36][5] = {
  {0x7,0x5,0x5,0x5,0x7}, {0x2,0x6,0x2,0x2,0x7}, {0x7,0x1,0x7,0x4,0x7}, {0x7,0x1,0x7,0x1,0x7}, {0x5,0x5,0x7,0x1,0x1}, // 0-4
  {0x7,0x4,0x7,0x1,0x7}, {0x7,0x4,0x7,0x5,0x7}, {0x7,0x1,0x2,0x4,0x4}, {0x7,0x5,0x7,0x5,0x7}, {0x7,0x5,0x7,0x1,0x7}, // 5-9
  {0x7,0x5,0x7,0x5,0x5}, // A (10)
  {0x7,0x5,0x6,0x5,0x7}, // B
  {0x7,0x4,0x4,0x4,0x7}, // C
  {0x6,0x5,0x5,0x5,0x6}, // D
  {0x7,0x4,0x7,0x4,0x7}, // E
  {0x7,0x4,0x7,0x4,0x4}, // F
  {0x7,0x4,0x5,0x5,0x7}, // G
  {0x5,0x5,0x7,0x5,0x5}, // H
  {0x7,0x2,0x2,0x2,0x7}, // I
  {0x3,0x1,0x1,0x5,0x2}, // J
  {0x5,0x5,0x6,0x5,0x5}, // K
  {0x4,0x4,0x4,0x4,0x7}, // L
  {0x5,0x7,0x5,0x5,0x5}, // M 
  {0x5,0x5,0x7,0x5,0x5}, // N (Low res M/N sim)
  {0x2,0x5,0x5,0x5,0x2}, // O 
  {0x7,0x5,0x7,0x4,0x4}, // P
  {0x2,0x5,0x5,0x6,0x3}, // Q
  {0x6,0x5,0x6,0x5,0x5}, // R
  {0x3,0x4,0x7,0x1,0x6}, // S
  {0x7,0x2,0x2,0x2,0x2}, // T
  {0x5,0x5,0x5,0x5,0x7}, // U
  {0x5,0x5,0x5,0x5,0x2}, // V
  {0x5,0x5,0x5,0x7,0x5}, // W
  {0x5,0x2,0x2,0x2,0x5}, // X
  {0x5,0x5,0x2,0x2,0x2}, // Y
  {0x7,0x1,0x2,0x4,0x7}  // Z
};

int getPixelIndex(int x, int y) {
  int newX = x; int newY = y;
  switch(rotation) {
    case 1: newX = 7 - y; newY = x; break;
    case 2: newX = 7 - x; newY = 7 - y; break;
    case 3: newX = y; newY = 7 - x; break;
    case 0: default: break; 
  }
  return newY * 8 + newX;
}

void runEffectLogic() {
  if (autoMode) { static unsigned long lg=0; if(millis()-lg>10000){lg=millis(); currentEffect++; if(currentEffect>15)currentEffect=0;} }

  switch(currentEffect) {
    case 11: if(clockStyle == 0) drawSequentialClock(); else if(clockStyle == 1) drawScrollClockLeft(); else drawScrollClockUp(); break;
    case 12: drawDice(); break;
    case 99: if(isPlayingCustom) playCustomFrame(); else currentEffect=0; break;
    case 0: { static long h=0; h+=256; for(int i=0;i<64;i++) matrix.setPixelColor(i, matrix.gamma32(matrix.ColorHSV(h+(i*1000)))); matrix.show(); delay(animationSpeed/3); } break; 
    case 1: effectFire(); break; 
    case 2: effectPlasma(); break;
    case 3: effectBounce(); break;
    case 4: { static int q=0; matrix.clear(); for(int i=0;i<64;i+=3) matrix.setPixelColor(i+q, CYAN); matrix.show(); q++; if(q>=3) q=0; delay(animationSpeed); } break;
    case 5: effectFade(); break; 
    case 6: effectSparkle(); break;
    case 7: { const byte h[]={0,102,255,255,126,60,24,0}; matrix.clear(); for(int y=0;y<8;y++)for(int x=0;x<8;x++)if((h[y]>>(7-x))&1)matrix.setPixelColor(getPixelIndex(x,y),RED); matrix.show(); delay(animationSpeed); } break;
    case 13: effectRain(); break;
    case 14: effectScanner(); break;
    case 15: effectSpiral(); break;
    default: currentEffect=0; break;
  }
}

String getFullClockString() {
  time_t now = time(nullptr); struct tm* t = localtime(&now);
  int h = t->tm_hour; int m = t->tm_min; int w = t->tm_wday; // 0=Sun
  String s = "";
  
  if(is12hFormat) {
    if(h==0)h=12; else if(h>12)h-=12;
  }
  char buf[10]; sprintf(buf, "%02d:%02d", h, m); s += String(buf);
  
  if(is12hFormat) {
     s += (t->tm_hour >= 12) ? " PM" : " AM";
  }
  
  if(showWeekday) {
    const char* days[] = {" SUN"," MON"," TUE"," WED"," THU"," FRI"," SAT"};
    s += String(days[w]);
  }
  return s;
}

int getCharIndex(char c) {
  if(c >= '0' && c <= '9') return c - '0';
  if(c >= 'A' && c <= 'Z') return c - 'A' + 10;
  if(c == ':') return -1; 
  if(c == ' ') return -2;
  return -2;
}

void drawSequentialClock() {
  static int step=0; static unsigned long ls=0; 
  unsigned long interval = (step%2==0)?2000:500;
  if(millis()-ls < interval) return; ls=millis();
  time_t now = time(nullptr); struct tm* t=localtime(&now);
  matrix.clear();
  if(step==0) { 
    int h=t->tm_hour; if(is12hFormat){if(h==0)h=12;else if(h>12)h-=12;}
    for(int y=0;y<5;y++)for(int x=0;x<3;x++) if((fontChars[h/10][y]>>(2-x))&1) matrix.setPixelColor(getPixelIndex(x,y+1), clockColor1);
    for(int y=0;y<5;y++)for(int x=0;x<3;x++) if((fontChars[h%10][y]>>(2-x))&1) matrix.setPixelColor(getPixelIndex(x+4,y+1), clockColor1);
  } else if(step==2) {
    int m=t->tm_min;
    for(int y=0;y<5;y++)for(int x=0;x<3;x++) if((fontChars[m/10][y]>>(2-x))&1) matrix.setPixelColor(getPixelIndex(x,y+1), clockColor2);
    for(int y=0;y<5;y++)for(int x=0;x<3;x++) if((fontChars[m%10][y]>>(2-x))&1) matrix.setPixelColor(getPixelIndex(x+4,y+1), clockColor2);
  }
  matrix.show(); step++; if(step>3) step=0;
}

void drawScrollClockLeft() {
  static int xScroll = 8; static unsigned long last=0; if(millis()-last<100) return; last=millis();
  String txt = getFullClockString(); 
  int width = txt.length() * 4; 
  matrix.clear(); int cursor = xScroll;
  
  for(int i=0; i<txt.length(); i++) {
    char c = txt[i];
    int idx = getCharIndex(c);
    
    if(idx == -1) { // Colon
       if(cursor>=0 && cursor<8) { matrix.setPixelColor(getPixelIndex(cursor, 2), WHITE); matrix.setPixelColor(getPixelIndex(cursor, 5), WHITE); } cursor += 2; 
    } else if(idx == -2) { // Space
       cursor += 3;
    } else {
       for(int y=0;y<5;y++)for(int x=0;x<3;x++) { 
         if((fontChars[idx][y]>>(2-x))&1) { 
           int dx = cursor + x; 
           if(dx>=0 && dx<8) matrix.setPixelColor(getPixelIndex(dx, y+1), xScroll%2==0?clockColor1:clockColor2); 
         } 
       } cursor += 4; 
    }
  }
  matrix.show(); xScroll--; if(xScroll < -(width)) xScroll = 8;
}

void drawScrollClockUp() {
  static int yScroll = 8; static unsigned long last=0; if(millis()-last<150) return; last=millis();
  
  time_t now = time(nullptr); struct tm* t=localtime(&now);
  int h=t->tm_hour; if(is12hFormat){if(h==0)h=12;else if(h>12)h-=12;}
  int m=t->tm_min;
  
  int totalH = 16; 
  if(is12hFormat) totalH += 8;
  if(showWeekday) totalH += 8;
  
  matrix.clear();
  
  auto drawN = [&](int n, int ox, int oy, uint32_t col) { 
     for(int y=0;y<5;y++)for(int x=0;x<3;x++) { 
        if((fontChars[n][y]>>(2-x))&1) { 
           int dy = oy + y; if(dy>=0 && dy<8) matrix.setPixelColor(getPixelIndex(ox+x, dy), col); 
        } 
     } 
  };
  
  int curY = yScroll;
  
  // Draw HH
  if(curY > -8 && curY < 8) { drawN(h/10, 0, curY, clockColor1); drawN(h%10, 4, curY, clockColor1); }
  curY += 8;
  
  // Draw MM
  if(curY > -8 && curY < 8) { drawN(m/10, 0, curY, clockColor2); drawN(m%10, 4, curY, clockColor2); }
  curY += 8;
  
  // Draw AM/PM
  if(is12hFormat) {
     int c1 = (t->tm_hour >= 12) ? 25 : 10; // P or A
     int c2 = 22; // M
     if(curY > -8 && curY < 8) { drawN(c1, 0, curY, WHITE); drawN(c2, 4, curY, WHITE); }
     curY += 8;
  }
  
  // Draw Day
  if(showWeekday) {
     const char* days[] = {"SU","MO","TU","WE","TH","FR","SA"};
     int w = t->tm_wday;
     int d1 = getCharIndex(days[w][0]);
     int d2 = getCharIndex(days[w][1]);
     if(curY > -8 && curY < 8) { drawN(d1, 0, curY, clockColor2); drawN(d2, 4, curY, clockColor2); }
  }
  
  matrix.show(); yScroll--; if(yScroll < -(totalH + 2)) yScroll = 8;
}

void effectScanner() {
  static int pos=0, dir=1; static unsigned long l=0; 
  if(millis()-l < animationSpeed/2) return; l=millis();
  matrix.clear(); for(int y=0; y<8; y++) matrix.setPixelColor(getPixelIndex(pos, y), RED);
  matrix.show(); pos+=dir; if(pos>=7 || pos<=0) dir=-dir;
}

void effectRain() {
  static unsigned long l=0; if(millis()-l<animationSpeed)return; l=millis();
  static byte r[8]; matrix.clear();
  for(int x=0;x<8;x++){ if(random(20)==1)r[x]=0; if(r[x]<8) { matrix.setPixelColor(getPixelIndex(x,r[x]), GREEN); r[x]++; } }
  matrix.show();
}

void effectSpiral() {
  static int i=0; static unsigned long l=0; if(millis()-l<animationSpeed/4)return; l=millis();
  matrix.setPixelColor(getPixelIndex(i%8,i/8), matrix.ColorHSV(i*1000)); matrix.show(); 
  i++; if(i>=64){i=0; matrix.clear();}
}

void effectFire() {
  static unsigned long l=0; if(millis()-l<100)return; l=millis();
  for(int i=0;i<64;i++) matrix.setPixelColor(i, matrix.Color(random(150,255),random(0,100),0)); matrix.show();
}

void effectPlasma() {
  static unsigned long l=0; if(millis()-l<50)return; l=millis(); static float t=0;
  for(int x=0;x<8;x++)for(int y=0;y<8;y++) { float v=sin(x*0.5+t)+sin(y*0.5+t); matrix.setPixelColor(getPixelIndex(x,y),matrix.ColorHSV((v+3)*40*100)); }
  t+=0.1; matrix.show();
}

void effectBounce() {
  static float x=3,y=3,vx=0.3,vy=0.2; static unsigned long l=0; if(millis()-l<30)return; l=millis();
  matrix.clear(); x+=vx; y+=vy; if(x<=0||x>=7)vx=-vx; if(y<=0||y>=7)vy=-vy;
  matrix.setPixelColor(getPixelIndex((int)x,(int)y),WHITE); matrix.show();
}

void effectSparkle() {
  int k=random(64); matrix.setPixelColor(k,WHITE); matrix.show(); delay(30); matrix.setPixelColor(k,0);
}

void effectFade() {
  static int b=0; static int d=5; 
  b+=d; if(b<=0 || b>=255) d=-d;
  for(int i=0;i<64;i++) matrix.setPixelColor(i, matrix.Color(0,0,b)); matrix.show(); delay(animationSpeed/4);
}

void drawDice() {
  static unsigned long lastRoll = 0; if(millis() - lastRoll < 2000) return; lastRoll = millis();
  int n = random(1, 7); matrix.clear(); uint32_t c = WHITE;
  if(n%2!=0) matrix.setPixelColor(getPixelIndex(3,3), c);
  if(n>1) { matrix.setPixelColor(getPixelIndex(1,1), c); matrix.setPixelColor(getPixelIndex(6,6), c); }
  if(n>3) { matrix.setPixelColor(getPixelIndex(6,1), c); matrix.setPixelColor(getPixelIndex(1,6), c); }
  if(n==6) { matrix.setPixelColor(getPixelIndex(1,3), c); matrix.setPixelColor(getPixelIndex(6,3), c); }
  matrix.show();
}

void loadAnimationByName(String name) {
  String filename = "/" + name + ".json"; if(!LittleFS.exists(filename)) return;
  File f = LittleFS.open(filename, "r"); DynamicJsonDocument doc(12000); deserializeJson(doc, f); JsonArray frames = doc.as<JsonArray>(); frameCount=0;
  for(JsonArray fr : frames) { if(frameCount>=10) break; for(int i=0;i<64;i++){ const char* h=fr[i]; if(h) customFrames[frameCount][i]=strtol(&h[1],NULL,16); else customFrames[frameCount][i]=0; } frameCount++; }
  f.close(); isPlayingCustom=true; autoMode=false; currentEffect=99;
}

void playCustomFrame() {
  static unsigned long lastF=0; if(millis()-lastF<animationSpeed)return; lastF=millis();
  for(int i=0;i<64;i++) matrix.setPixelColor(getPixelIndex(i%8,i/8), customFrames[currentFrameIndex][i]);
  matrix.show(); currentFrameIndex=(currentFrameIndex+1)%frameCount;
}
