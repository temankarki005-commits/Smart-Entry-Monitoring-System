#include "oled_display.h"
#include "config.h"


Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setupOLED() {
    Wire.begin(21, 22);
    display.begin(0x3C, true);
    display.setTextColor(SH110X_WHITE);
    display.setTextSize(1);
    showMessage("Starting SEMS...");
    LOG("✅ OLED initialized");
}

void showMessage(String msg) {
    display.clearDisplay();
    display.setCursor(0,20);
    display.println(msg);
    display.display();
    LOG("OLED message: " + msg);
}

void showError(String msg) {
    display.clearDisplay();
    display.setCursor(0,20);
    display.println("ERROR");
    display.println(msg);
    display.display();
    LOG("OLED ERROR: " + msg);
}

void showPlaceFingerPrompt() {
    display.clearDisplay();
    display.setCursor(0,10);
    display.println("IN STAFF MODE");
    display.setCursor(0,23);
    display.println("--If you're visitor press the button.");
    display.display();
    LOG("OLED: prompt shown");
}

void showMultiLineMessage(String line1, String text) {
    display.clearDisplay();
    display.setTextSize(1);
    
    // Show title on top
    display.setCursor(0, 5);
    display.println(line1);
    
    int maxChars = 21;  // Characters per line
    int start = 0;
    int lineNum = 0;
    String remaining = text;
    
    while (remaining.length() > 0 && lineNum < 4) {  // Max 4 lines
        String line;
        
        if (remaining.length() > maxChars) {
            // Find last space to break word
            int lastSpace = remaining.lastIndexOf(' ', maxChars);
            if (lastSpace > 0) {
                line = remaining.substring(0, lastSpace);
                remaining = remaining.substring(lastSpace + 1);
            } else {
                line = remaining.substring(0, maxChars);
                remaining = remaining.substring(maxChars);
            }
        } else {
            line = remaining;
            remaining = "";
        }
        
        display.setCursor(0, 20 + (lineNum * 12));
        display.println(line);
        lineNum++;
    }
    
    display.display();
}