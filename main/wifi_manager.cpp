#include "wifi_manager.h"
#include "oled_display.h"
#include "config.h"

#define WIFI_SSID     "Hi"//use your wifi credentials here.
#define WIFI_PASSWORD "12345678"
#define WIFI_TIMEOUT  15000 // 15 seconds max

void connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) return;

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    showMessage("Connecting\nWiFi...");

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > WIFI_TIMEOUT) {
            showError("WiFi timeout!\nCheck network.");
            LOG("❌ WiFi connection timed out");
            return;
        }
        delay(500);
    }

    LOG("✅ WiFi connected: " + WiFi.localIP().toString());
    showMessage("WiFi connected\n" + WiFi.localIP().toString());
    delay(1000);
}
