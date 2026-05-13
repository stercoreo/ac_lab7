#include "dac_driver.h"

#define DAC_ADDR   0x94  // I2C address of CS43L22 DAC
#define I2C_WAIT   10    // I2C timeout in ms

void DAC_Setup(void)
{
    // Release reset via PD4 (Audio_RST)
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
    HAL_Delay(10); // Wait for DAC to wake up after reset

    uint8_t buf[2];

    // Unlock protected registers
    buf[0] = 0x0D; buf[1] = 0x01;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x00; buf[1] = 0x99;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x47; buf[1] = 0x80;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x32; buf[1] = 0xFF;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x32; buf[1] = 0x7F;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Lock protected registers
    buf[0] = 0x00; buf[1] = 0x00;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Output routing: headphones on, speaker off
    buf[0] = 0x04; buf[1] = 0xAF;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x0D; buf[1] = 0x70;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Clocking: auto-detect
    buf[0] = 0x05; buf[1] = 0x81;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // I2S interface setup
    buf[0] = 0x06; buf[1] = 0x07;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x0A; buf[1] = 0x00;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x27; buf[1] = 0x00;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Headphone volume (channels A and B)
    buf[0] = 0x1A; buf[1] = 0x0A;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
    buf[0] = 0x1B; buf[1] = 0x0A;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Master volume
    buf[0] = 0x1F; buf[1] = 0x0F;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Power on DAC
    buf[0] = 0x02; buf[1] = 0x9E;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
}

void DAC_PlayNote(soundToneType pitch, uint32_t duration_ms)
{
    uint8_t buf[2];

    // Clear previous beep state
    buf[0] = 0x1D; buf[1] = 0x00;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Load frequency for the requested note into reg 0x1C
    buf[0] = 0x1C;
    switch (pitch)
    {
        case C4: buf[1] = 0x00; break;
        case C5: buf[1] = 0x10; break;
        case D5: buf[1] = 0x20; break;
        case E5: buf[1] = 0x30; break;
        case F5: buf[1] = 0x40; break;
        case G5: buf[1] = 0x50; break;
        case A5: buf[1] = 0x60; break;
        case B5: buf[1] = 0x70; break;
        case C6: buf[1] = 0x80; break;
        case D6: buf[1] = 0x90; break;
        case E6: buf[1] = 0xA0; break;
        case F6: buf[1] = 0xB0; break;
        case G6: buf[1] = 0xC0; break;
        case A6: buf[1] = 0xD0; break;
        case B6: buf[1] = 0xE0; break;
        case C7: buf[1] = 0xF0; break;
        default: buf[1] = 0x00; break;
    }
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Start continuous beep (0xC0 = continuous mode)
    buf[0] = 0x1E; buf[1] = 0xC0;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);

    // Wait for the specified duration
    HAL_Delay(duration_ms);

    // Stop beep
    buf[0] = 0x1E; buf[1] = 0x00;
    HAL_I2C_Master_Transmit(&hi2c1, DAC_ADDR, buf, 2, I2C_WAIT);
}

// Toggle an LED and play the given note for 300 ms
void PlayWithLight(uint16_t pin, soundToneType note)
{
    HAL_GPIO_TogglePin(GPIOD, pin);
    DAC_PlayNote(note, 300);
    HAL_Delay(100);
}
