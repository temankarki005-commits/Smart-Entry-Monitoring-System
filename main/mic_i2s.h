#pragma once
#include <driver/i2s.h>

#define I2S_WS      25
#define I2S_SD      33
#define I2S_SCK     26
#define I2S_PORT    I2S_NUM_0
#define SAMPLE_RATE 16000

void setupI2SMic();
