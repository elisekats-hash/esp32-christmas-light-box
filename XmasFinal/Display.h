#ifndef DISPLAY_H
#define DISPLAY_H
#include <Arduino.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define LATCH_PIN D0
#define CLOCK_PIN D1
#define DATA_PIN D2
#define OLED_SDA D4
#define OLED_SCL D5
#define POWER_LED D8
#define BUTTON_PIN D6
#define WHITE SH110X_WHITE
void displaySetup();
void drawMainMenu();
void displayTest(const char* msg, int x, int y);
void displayOLED();
void clearOLED();
void setUpLEDs();
void updateShiftRegister();
void updateLEDs();
void updateLEDPattern(int mode, int level);
void resetLEDPattern();
void powerLED(int on);
void resetPatternState();
void drawFirework(int startFrame, int launchX, int peakY);
void captureParticles4();
void drawMessage4();
void pattern0();
void pattern1();
void pattern2();
void pattern3();
void pattern4();
void pattern5();
void pattern6();
void pattern7();
void pattern8();
void pattern9();
void buttonSetup();
#endif
