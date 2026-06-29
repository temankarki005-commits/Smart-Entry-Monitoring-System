#include "fingerprint.h"
#include "oled_display.h"
#include "wifi_manager.h"
#include "firebase_manager.h"
#include "config.h"
#include <HTTPClient.h>

HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

// Function to play welcome message
void playWelcomeMessage(String name) {
    if (WiFi.status() != WL_CONNECTED) return;
    
    HTTPClient http;
    String url = "http://" + String(SERVER_IP) + ":" + String(SERVER_PORT) + "/tts";
    String msg = "Welcome " + name;
    
    http.begin(url);
    http.addHeader("Content-Type", "text/plain");
    http.setTimeout(5000);
    
    int code = http.POST(msg);
    if (code == 200) {
        unsigned int waitTime = msg.length() * 70;
        if (waitTime < 1200) waitTime = 1200;
        delay(waitTime);
    }
    http.end();
}

// Function to play access denied message
void playAccessDenied() {
    if (WiFi.status() != WL_CONNECTED) return;
    
    HTTPClient http;
    String url = "http://" + String(SERVER_IP) + ":" + String(SERVER_PORT) + "/tts";
    String msg = "No Match. Fingerprint not recognized.";
    
    http.begin(url);
    http.addHeader("Content-Type", "text/plain");
    http.setTimeout(5000);
    
    int code = http.POST(msg);
    if (code == 200) {
        unsigned int waitTime = msg.length() * 70;
        if (waitTime < 1500) waitTime = 1500;
        delay(waitTime);
    }
    http.end();
}

void setupFingerprint() {
    mySerial.begin(57600, SERIAL_8N1, FINGERPRINT_RX, FINGERPRINT_TX);
    finger.begin(57600);
    if (!finger.verifyPassword()) {
        showError("Fingerprint\nSensor Error!");
        while (1) delay(1000);
    }
    LOG("✅ Fingerprint initialized");
}

bool runStaffScan() {
    uint8_t p = finger.getImage();
    if (p != FINGERPRINT_OK) {
        if (p == FINGERPRINT_NOFINGER) return false;
        return false;
    }

    p = finger.image2Tz();
    if (p != FINGERPRINT_OK) return false;

    p = finger.fingerSearch();
    if (p == FINGERPRINT_OK) {
        handleStaffMatch(finger.fingerID);
        return true;
    } else {
        // NO MATCH FOUND
        showMessage("NO MATCH\nTry again...");
        playAccessDenied();  // 👈 PLAY ACCESS DENIED AUDIO
        delay(2000);
        showPlaceFingerPrompt();
        return false;
    }
}

void handleStaffMatch(uint8_t id) {
    String name, post;
    switch (id) {
        case 1: name = "Yangchen Lama";  post = "Project Member"; break;
        case 2: name = "Nozomi Giri";    post = "Project Member"; break;//these are examples of the details (can also be fetched from db if necessary)
        case 3: name = "Nayan Karki";    post = "Project Member"; break;
        case 4: name = "Dol Raj Giri";   post = "Project Member"; break;
        case 5: name = "Bibek";          post = "Project Member"; break;
        default:
            showMessage("Unknown ID\n" + String(id));
            delay(2000);
            showPlaceFingerPrompt();
            return;
    }

    // Show on OLED
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 5);
    display.println("Welcome");
    display.setCursor(0, 25);
    display.println(name);
    display.setCursor(0, 45);
    display.println(post);
    display.display();
    
    sendToFirebase(id, name, post);
    
    // Play welcome message
    playWelcomeMessage(name);
    
    LOG("✅ Staff matched: " + name);
    
    delay(2000);
    showPlaceFingerPrompt();
}