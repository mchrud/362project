#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "adc.h"
#include "display.h"
#include "lcd.h"
#include "pwm.h"
#include "sd.h"

#define SAVE_BTN_PIN         13
#define TOTAL_SAMPLE_RATE_HZ 40000.0f // 40 kHz total = 10 kHz per channel across 4 channels

//main.c
int main(void) {
    //init uart 
    stdio_init_all();
    sleep_ms(500);
    printf("Team 84 Oscilloscope Initializing...\n");


    gpio_init(SAVE_BTN_PIN);
    gpio_set_dir(SAVE_BTN_PIN, GPIO_IN);
    gpio_pull_up(SAVE_BTN_PIN);

    //hardware init 
    init_pwm();
    init_four_waveforms();

    LCD_Setup();
    LCD_Clear(BLACK);

    init_sdcard_io();
    init_sd_card();

    init_adc_dma(TOTAL_SAMPLE_RATE_HZ);
    adc_cap_start(); // start sample dma capture 
    uint32_t save_index = 0;
    bool prev_btn = true;

    //cap and disp loop 
    for (;;) {
        if (adc_cap_fin()) {
            //plot onto LCD 
            LCD_DrawWaveforms();

            // save CSV snapshot on GPIO 13 button press OR 's' over serial
            bool curr_btn = gpio_get(SAVE_BTN_PIN);
            int key = getchar_timeout_us(0);
            if ((prev_btn && !curr_btn) || key == 's' || key == 'S') {
                char filename[16];
                snprintf(filename, sizeof(filename), "WAVE%03lu.CSV", (unsigned long)(save_index % 1000));
                if (sd_save_waveforms(filename)) {
                    save_index++;
                }
            }
            prev_btn = curr_btn;

            //next dma cap
            adc_cap_start();
        }
    }

    return 0;
}