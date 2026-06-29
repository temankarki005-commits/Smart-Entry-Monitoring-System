#include "visitor_mode.h"
#include "wifi_manager.h"
#include "oled_display.h"
#include "mic_i2s.h"
#include "config.h"
#include <HTTPClient.h>
#include <driver/i2s.h>

// ===== SERVER ENDPOINTS =====
#define SERVER_URL_1 "http://" SERVER_IP ":" STR(SERVER_PORT) "/upload_chunk"
#define SERVER_URL_2 "http://" SERVER_IP ":" STR(SERVER_PORT) "/upload_chunk1"
#define TTS_URL      "http://" SERVER_IP ":" STR(SERVER_PORT) "/tts"

#define STR(x) STR2(x)
#define STR2(x) #x

// ===== RECORDING CONFIG (7 SECONDS) =====
#define RECORD_TIME  7                     // 7 seconds recording
#define SAMPLE_RATE  16000
#define NUM_SAMPLES  (SAMPLE_RATE * RECORD_TIME)  // 112,000 samples

static int32_t *i2sBuffer = nullptr;
static uint8_t *wavData   = nullptr;

// ===== FUNCTION TO PLAY AUDIO =====
static void playAudio(String text) {
    if (WiFi.status() != WL_CONNECTED) return;
    
    HTTPClient http;
    http.begin(TTS_URL);
    http.addHeader("Content-Type", "text/plain");
    http.setTimeout(10000);
    
    int code = http.POST(text);
    if (code == 200) {
        unsigned int waitTime = text.length() * 70;
        if (waitTime < 1200) waitTime = 1200;
        delay(waitTime);
    }
    http.end();
}

// ===== FUNCTION TO SHOW MESSAGE ON OLED (Multi-line) =====
static void showOLEDMessage(String line1, String line2 = "", String line3 = "") {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 5);
    display.println(line1);
    if (line2.length() > 0) {
        display.setCursor(0, 25);
        display.println(line2);
    }
    if (line3.length() > 0) {
        display.setCursor(0, 45);
        display.println(line3);
    }
    display.display();
}

// ===== WAV HEADER =====
static void addWavHeader(uint8_t *wav, int dataSize) {
    const int16_t bitsPerSample = 16;
    const int16_t numChannels   = 1;
    const int     byteRate      = SAMPLE_RATE * numChannels * bitsPerSample / 8;
    const int16_t blockAlign    = numChannels * bitsPerSample / 8;

    memcpy(wav, "RIFF", 4);
    *(int*)(wav+4) = dataSize + 36;
    memcpy(wav+8, "WAVEfmt ", 8);
    *(int*)(wav+16) = 16;
    *(short*)(wav+20) = 1;
    *(short*)(wav+22) = numChannels;
    *(int*)(wav+24) = SAMPLE_RATE;
    *(int*)(wav+28) = byteRate;
    *(short*)(wav+32) = blockAlign;
    *(short*)(wav+34) = bitsPerSample;
    memcpy(wav+36, "data", 4);
    *(int*)(wav+40) = dataSize;
}

// ===== RECORD AUDIO (7 SECONDS) =====
static bool recordAudio() {
    size_t bytesRead;
    int captured = 0;
    unsigned long startTime = millis();
    
    memset(i2sBuffer, 0, NUM_SAMPLES * sizeof(int32_t));
    
    // Record for 7 seconds (or until NUM_SAMPLES reached)
    while (captured < NUM_SAMPLES && (millis() - startTime) < 7000) {
        i2s_read(I2S_PORT,
                 (uint8_t*)i2sBuffer + captured * 4,
                 1024,
                 &bytesRead,
                 100);
        
        if (bytesRead > 0) {
            captured += bytesRead / 4;
        }
        delay(5);
    }
    
    if (captured < 1000) {
        Serial.println("⚠️ No voice detected");
        return false;
    }
    
    Serial.printf("🎤 Recorded %d samples (%.1f seconds)\n", captured, captured / 16000.0);
    
    int idx = 44;
    for (int i = 0; i < captured; i++) {
        int16_t s = (int16_t)(i2sBuffer[i] >> 11);
        wavData[idx++] = s & 0xFF;
        wavData[idx++] = (s >> 8) & 0xFF;
    }
    addWavHeader(wavData, captured * 2);
    
    return true;
}

// ===== SEND TO SERVER =====
static String sendToServer(uint8_t *data, size_t len, const char* url) {
    for (int attempt = 0; attempt < 3; attempt++) {
        if (WiFi.status() != WL_CONNECTED) {
            connectWiFi();
        }

        HTTPClient http;
        http.begin(url);
        http.setTimeout(15000);
        http.addHeader("Content-Type", "application/octet-stream");
        http.addHeader("Chunk-Number", "0");
        http.addHeader("Last-Chunk", "1");

        int resp = http.sendRequest("POST", data, len);
        if (resp > 0) {
            String body = http.getString();
            http.end();
            return body;
        }
        http.end();
        delay(1000);
    }
    return "";
}

// ===== JSON EXTRACTOR =====
static String extractJSON(const String &json, const String &key) {
    String search = "\"" + key + "\":\"";
    int start = json.indexOf(search);
    if (start == -1) return "";
    start += search.length();
    int end = json.indexOf("\"", start);
    if (end == -1) return "";
    return json.substring(start, end);
}

// ===== MAIN VISITOR MODE =====
void runVisitorMode() {
    Serial.println("\n👤 VISITOR MODE");
    
    showOLEDMessage("Visitor Mode", "Initializing...");
    setupI2SMic();
    delay(300);

    i2sBuffer = (int32_t*)malloc(NUM_SAMPLES * sizeof(int32_t));
    wavData   = (uint8_t*)malloc(NUM_SAMPLES * 2 + 128);

    if (!i2sBuffer || !wavData) {
        showOLEDMessage("ERROR", "Memory alloc", "failed!");
        return;
    }

    // ========== ITERATION 1: Name & Purpose ==========
    showOLEDMessage("Tell your", "name & purpose");
    playAudio("What is your name and purpose of visit?");
    
    showOLEDMessage("LISTENING...", "Speak now");
    delay(200);
    
    if (recordAudio()) {

        showOLEDMessage("PROCESSING...", "Please wait");
        String response = sendToServer(wavData, NUM_SAMPLES * 2 + 44, SERVER_URL_1);
        String location = extractJSON(response, "location_guidance");
        
        if (location.length() > 0) {
            showMultiLineMessage("Go to:", location);
            playAudio(location);
        } else {
            showMultiLineMessage("Go to:", "Please go to reception in Block F, first floor.");
            playAudio("Please go to reception in Block F, first floor.");
        }
    } else {
        showOLEDMessage("No voice", "detected");
        playAudio("I couldn't hear you. Please try again later.");
    }
    
    delay(500);
    
    // ========== ITERATION 2: First Question ==========
    showOLEDMessage("Any", "questions?");
    playAudio("Do you have any questions?");
    
    showOLEDMessage("LISTENING...", "Speak now");
    delay(200);
    
    if (recordAudio()) {

        showOLEDMessage("PROCESSING...", "Thinking...");
        String response = sendToServer(wavData, NUM_SAMPLES * 2 + 44, SERVER_URL_2);
        String reply = extractJSON(response, "response");
        
        if (reply.length() > 0) {
            showMultiLineMessage("AI says:", reply);
            playAudio(reply);
        }
    } else {
        showOLEDMessage("No question", "detected");
        playAudio("No questions? That's fine.");
    }
    
    delay(500);
    
    // ========== ITERATION 3: Second Question ==========
    showOLEDMessage("Any other", "questions?");
    playAudio("Do you have any other questions?");
    
    showOLEDMessage("LISTENING...", "Speak now");
    delay(200);
    
    if (recordAudio()) {

        showOLEDMessage("PROCESSING...", "Thinking...");
        String response = sendToServer(wavData, NUM_SAMPLES * 2 + 44, SERVER_URL_2);
        String reply = extractJSON(response, "response");
        
        if (reply.length() > 0) {
            showMultiLineMessage("AI says:", reply);
            playAudio(reply);
        }   
    }
    
        // ========== AFTER 3 ITERATIONS: GREETING MESSAGE ==========
 
        // Show goodbye message on OLED
    showOLEDMessage("welcome to KEC", "Have a nice day");
    
    // 👇 SPEAKER GREETING AFTER 3 ITERATIONS 👇
    playAudio("welcome to KEC. Have a nice day!");
    
    // Small delay to let audio finish and ensure OLED is visible
    delay(1500);

    free(i2sBuffer);
    free(wavData);
    i2s_driver_uninstall(I2S_PORT);

    Serial.println("✅ Visitor Mode Ended");
}