#include "oled_display.h"
#include "fingerprint.h"
#include "wifi_manager.h"
#include "mode_switch.h"
#include "visitor_mode.h"
#include "mic_i2s.h"
#include "config.h"
#include "time.h"

const char* NTP_SERVER       = "pool.ntp.org";
const long  GMT_OFFSET_SEC   = 20700; // Nepal +5:45
const int   DAYLIGHT_OFFSET  = 0;

void initTime() {
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET, NTP_SERVER);
    struct tm timeinfo;
    int tries = 0;
    while (!getLocalTime(&timeinfo) && tries < 10) {
        delay(500);
        tries++;
    }
    LOG(tries < 10 ? "✅ NTP time set" : "⚠️ NTP time failed");
}

void setup() {
    Serial.begin(115200);
    setupOLED();
    setupFingerprint();
    connectWiFi();
    initTime();
    initModeSwitch();
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    showPlaceFingerPrompt();
        // ✅ ADD THIS - Show WiFi signal after connection
    // if (WiFi.status() == WL_CONNECTED) {
    //     int rssi = WiFi.RSSI();
    //     Serial.printf("📡 WiFi RSSI: %d dBm\n", rssi);
    //     if (rssi < -70) {
    //         Serial.println("⚠️ Weak signal! May cause delays");
    //     } else {
    //         Serial.println("✅ Signal strength good");
    //     }
    // }

}

void loop() {
    static unsigned long lastPress = 0;

    // Button debounce — switch to visitor mode
    if (digitalRead(BUTTON_PIN) == LOW && millis() - lastPress > 300) {
        lastPress = millis();
        setMode(VISITOR_MODE);
    }

    if (getMode() == STAFF_MODE) {
        runStaffScan();
    } else {
        runVisitorMode();
        setMode(STAFF_MODE);
        showPlaceFingerPrompt();
    }

    delay(50);
}
