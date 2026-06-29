#ifndef MODE_SWITCH_H
#define MODE_SWITCH_H

// Define system modes
enum SystemMode {
    STAFF_MODE,    // default mode
    VISITOR_MODE   // triggered by button
};

// Initialize the mode system
void initModeSwitch();

// Set current mode
void setMode(SystemMode mode);

// Get current mode
SystemMode getMode();

#endif