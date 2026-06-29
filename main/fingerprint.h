#pragma once
#include <Arduino.h>
#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>

void setupFingerprint();
bool runStaffScan();
void handleStaffMatch(uint8_t id);
