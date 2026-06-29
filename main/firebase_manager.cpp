#include "firebase_manager.h"
#include "wifi_manager.h"
#include "config.h"
#include <HTTPClient.h>

#define FIREBASE_URL "YOUR API KEY" //non authenticated api key is used here for simplicity

String getTimestamp() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) return "unknown";
    char buf[25];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return String(buf);
}

void sendToFirebase(uint8_t id, String name, String post) {
    if (WiFi.status() != WL_CONNECTED) {
        LOG("⚠️ WiFi not connected — skipping Firebase log");
        return;
    }

    String payload = "{\"id\":" + String(id) +
                     ",\"name\":\"" + name +
                     "\",\"post\":\"" + post +
                     "\",\"timestamp\":\"" + getTimestamp() + "\"}";

    HTTPClient http;
    http.begin(String(FIREBASE_URL) + "/staff_logs.json");
    http.setTimeout(8000);
    http.addHeader("Content-Type", "application/json");
    int code = http.POST(payload);
    LOG(code > 0 ? "✅ Firebase logged" : "❌ Firebase failed: " + String(code));
    http.end();
}
