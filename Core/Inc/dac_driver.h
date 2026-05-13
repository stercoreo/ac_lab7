#pragma once
#include "stm32f4xx_hal.h"

// External handles for I2C and I2S peripherals
extern I2C_HandleTypeDef hi2c1;
extern I2S_HandleTypeDef hi2s3;

// Enum of available musical notes for the beep generator
typedef enum
{
    C4 = 0,
    C5, D5, E5, F5, G5, A5, B5,   // 5th octave
    C6, D6, E6, F6, G6, A6, B6,   // 6th octave
    C7,                             // 7th octave
    MAX_VALUE
} soundToneType;

// Initialize CS43L22 DAC via I2C
void CS43L22_Init(void);

// Play a single beep with given pitch and duration
void CS43L22_Beep(soundToneType pitch, uint32_t duration_ms);

// Toggle an LED and play a note for 300ms
void NoteWithLed(uint16_t pin, soundToneType note);
