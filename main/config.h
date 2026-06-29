#pragma once
#include <Arduino.h>

// ===== DEBUG =====
#define DEBUG 1
#if DEBUG
  #define LOG(x) Serial.println(x)
#else
  #define LOG(x)
#endif

// ===== PINS =====
#define BUTTON_PIN      27
#define OLED_SDA        21
#define OLED_SCL        22
#define FINGERPRINT_RX  18
#define FINGERPRINT_TX  19


// ===== SERVER IP (CHANGE TO YOUR LAPTOP IP) =====
#define SERVER_IP "10.132.185.207"//use you ip here , do ipconfig in cmd
#define SERVER_PORT 8000
