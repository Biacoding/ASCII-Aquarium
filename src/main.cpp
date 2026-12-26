// Expose the sketch dependencies to PlatformIO's library scanner.
#include <Arduino.h>
#include <FS.h>
#include <SPI.h>
#include <Preferences.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <XPT2046_Touchscreen.h>

// Prototypes normally added by the Arduino sketch preprocessor.
void endCaptureSdSession();
void restoreMainCanvasAfterSlowCapture();
uint16_t rgb565From888(int r8, int g8, int b8);
void applyAmbientLight();
void drawButton(TFT_eSprite& s, int x, int y, int w, int h,
                const char* label, uint16_t fg, uint16_t bg);
#include "../ASCII_Aquarium_CYD/ASCII_Aquarium_CYD_2.39.ino"
