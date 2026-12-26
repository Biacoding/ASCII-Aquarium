#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "../User_Setup.h"

#define PROGMEM
#define PI 3.141592653589793
enum {LOW, HIGH, OUTPUT, INPUT_PULLUP, HSPI, VSPI, FILE_WRITE, WIFI_STA, WL_CONNECTED};
enum {CARD_NONE=0, WIFI_OFF=0, WIFI_AUTH_OPEN=0, WIFI_SCAN_RUNNING=-1};
static unsigned long ticks = 1000;
unsigned long millis() { return ticks; }
void delay(unsigned long ms) { ticks += ms; }
unsigned esp_random() { return unsigned(time(nullptr)) ^ rand(); }
void randomSeed(unsigned seed) { srand(seed); }
long random(long low, long high) {
    return high <= low ? low : low + (unsigned(rand()) * 32768u + rand()) % (high-low);
}
long random(long high) { return random(0, high); }
long map(long v,long a,long b,long c,long d) { return (v-a)*(d-c)/(b-a)+c; }
template<class T> T min(T a,T b) { return a<b ? a:b; }
template<class T> T max(T a,T b) { return a>b ? a:b; }
void pinMode(int,int) {}
void digitalWrite(int,int) {}
int digitalRead(int) { return HIGH; }
bool ledcAttach(int,int,int) { return true; }
void ledcWrite(int,int) {}
struct {
    void begin(int) {}
} Serial;
struct {
    unsigned getFreeHeap(){return 0;}
    unsigned getHeapSize(){return 0;}
    unsigned getFreePsram(){return 0;}
    unsigned getPsramSize(){return 0;}
} ESP;
struct SPIClass {
    SPIClass(int) {}
    void begin(...) {}
    void setFrequency(int) {}
};
struct TS_Point {int x,y;};
static TS_Point pointer;
struct XPT2046_Touchscreen {
    XPT2046_Touchscreen(int,int) {}
    bool begin(SPIClass&) {return true;}
    void setRotation(int) {}
    bool touched() {return pointer.x>=0;}
    TS_Point getPoint() {return pointer;}
};

// Offline desktop peripherals. Settings live for the lifetime of the sketch.
struct Preferences {
    void begin(...) {}
    void end() {}
    int getUChar(const char*,int fallback) {return fallback;}
    int getInt(const char*,int fallback) {return fallback;}
    bool getBool(const char*,bool fallback) {return fallback;}
    unsigned getULong(const char*,unsigned fallback) {return fallback;}
    unsigned getUShort(const char*,unsigned fallback) {return fallback;}
    float getFloat(const char*,float fallback) {return fallback;}
    int getBytesLength(...) {return 0;}
    int getBytes(...) {return 0;}
    int getString(...) {return 0;}
    void putUChar(...) {}
    void putInt(...) {}
    void putBool(...) {}
    void putULong(...) {}
    void putUShort(...) {}
    void putFloat(...) {}
    void putBytes(...) {}
    void putString(...) {}
};
struct File {
    operator bool() const {return false;}
    int write(...) {return 0;}
    void close() {}
};
struct {
    bool begin(...) {return false;}
    void end() {}
    int cardType() {return CARD_NONE;}
    unsigned cardSize() {return 0;}
    bool exists(...) {return false;}
    bool mkdir(...) {return false;}
    File open(...) {return {};}
} SD;
struct String {
    const char* c_str(){return "";}
    int length(){return 0;}
};
struct {
    void mode(...) {}
    void setSleep(...) {}
    void begin(...) {}
    void disconnect(...) {}
    int status(){return 0;}
    int scanComplete(){return 0;}
    int scanNetworks(...) {return 0;}
    void scanDelete() {}
    int encryptionType(int){return 0;}
    int RSSI(int=0){return 0;}
    String SSID(int){return {};}
} WiFi;
void configTzTime(...) {}
bool getLocalTime(...) {return false;}
void yield() {}
