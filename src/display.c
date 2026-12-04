#include "display.h"
#include "lcd.h"
#include "adc.h"
#include <stdbool.h>
#include "pico/stdlib.h"

//display.c
static uint16_t prev_y[NUM_CHANNELS][SAMPLES_PER_CHANNEL];
static bool first_frame = true;

void lcd_init(void) {
    LCD_Setup();
}

void LCD_DrawWaveforms(void) {
    const uint16_t ch_colors[NUM_CHANNELS] = { YELLOW, CYAN, GREEN, MAGENTA };
    uint16_t curr_y[NUM_CHANNELS][SAMPLES_PER_CHANNEL];

    // Map 12-bit ADC values (0..4095) to landscape screen Y (232 = bottom 0V, 18 = top 3.3V)
    for (uint x = 0; x < SAMPLES_PER_CHANNEL; x++) {
        for (uint ch = 0; ch < NUM_CHANNELS; ch++) {
            uint16_t raw = adc_raw_buf[x * NUM_CHANNELS + ch];
            curr_y[ch][x] = (uint16_t)(232 - ((uint32_t)raw * 214) / 4095);
        }
    }

    // Erase only the previous frame's waveform segments (prevents full-screen flicker)
    if (!first_frame) {
        for (uint ch = 0; ch < NUM_CHANNELS; ch++) {
            for (uint x = 0; x < SAMPLES_PER_CHANNEL - 1; x++) {
                LCD_DrawLine(x, prev_y[ch][x], x + 1, prev_y[ch][x + 1], BLACK);
            }
        }
    }

    // Draw reference crosshairs and top-bar channel legend
    LCD_DrawLine(0, 125, 319, 125, GRAY);
    LCD_DrawLine(160, 16, 160, 239, GRAY);
    LCD_DrawString(4,   2, YELLOW,  BLACK, "CH0", 12, 0);
    LCD_DrawString(36,  2, CYAN,    BLACK, "CH1", 12, 0);
    LCD_DrawString(68,  2, GREEN,   BLACK, "CH2", 12, 0);
    LCD_DrawString(100, 2, MAGENTA, BLACK, "CH3", 12, 0);

    // Draw new 4-channel traces
    for (uint ch = 0; ch < NUM_CHANNELS; ch++) {
        for (uint x = 0; x < SAMPLES_PER_CHANNEL - 1; x++) {
            LCD_DrawLine(x, curr_y[ch][x], x + 1, curr_y[ch][x + 1], ch_colors[ch]);
            prev_y[ch][x] = curr_y[ch][x];
        }
        prev_y[ch][SAMPLES_PER_CHANNEL - 1] = curr_y[ch][SAMPLES_PER_CHANNEL - 1];
    }

    first_frame = false;
}