#pragma once
#include <Arduino.h>
#include <WiFi.h>

void sendToFirebase(uint8_t id, String name, String post);
String getTimestamp();
