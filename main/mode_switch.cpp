#include "mode_switch.h"

// Current system mode (static: private to this file)
static SystemMode currentMode = STAFF_MODE;

// Initialize system
void initModeSwitch() {
    currentMode = STAFF_MODE;
}

// Set the current mode
void setMode(SystemMode mode) {
    currentMode = mode;
}

// Get the current mode
SystemMode getMode() {
    return currentMode;
}