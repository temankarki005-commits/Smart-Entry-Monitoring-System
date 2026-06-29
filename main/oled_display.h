#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
extern Adafruit_SH1106G display;

void setupOLED();
void showMessage(String msg);
void showError(String msg);
void showPlaceFingerPrompt();
void showMultiLineMessage(String line1, String text);