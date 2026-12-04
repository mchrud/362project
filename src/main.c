#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include "hardware/spi.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include <stdio.h>
#include "lcd.h"
#include "display.h"
#include <math.h>
#include "pwm.h"
#include "sd.h"



//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////


int main() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    // Initialize LCD
    stdio_init_all();
    display();
    init_pwm();

    bool saved = 0;

    while(1)
    {
        // Update comparator PWM based on potentiometer
        update_pwm_duty_cycle(read_pwm_pot());

        // Save waveform to SD card 
        if(!saved)
        {
            if(sd_save_waveforms("waves.csv"))
            {
                printf("Saved correctly\n");
            }
            else
            {
                printf("Saved fail\n");
            }

            saved = 1;
        }
    }
    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
   
    
    ////////////////////////////////////
    // All your code goes below.
   
}