#ifndef BUZZER_H
#define BUZZER_H
#include <Arduino.h>
#define BUZZER_PIN D7
void buzzerSetup();
void buzzerUpdate();
void buzzerPlay();
void buzzerPause();
void buzzerResume();
void buzzerStop();
void buzzerToggle();
void buzzerVolumeUp();
void buzzerVolumeDown();
void buzzerNextSong();
#endif
