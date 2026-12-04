#include <stdio.h>
#include "display.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include "hardware/spi.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"



//////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////


int main() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    stdio_init_all();

    sleep_ms(1000);

    // Initialize LCD
    lcd_init();

    // Test colors
    lcd_fill_screen(BLACK);
    sleep_ms(500);

    lcd_fill_screen(RED);
    sleep_ms(500);

    lcd_fill_screen(GREEN);
    sleep_ms(500);

    lcd_fill_screen(BLUE);
    sleep_ms(500);

    // Return to black
    lcd_fill_screen(BLACK);

    // Draw white border
    lcd_draw_hline(0, 0, 320, WHITE);
    lcd_draw_hline(0, 239, 320, WHITE);

    lcd_draw_vline(0, 0, 240, WHITE);
    lcd_draw_vline(319, 0, 240, WHITE);

    while (true) 
    {
        tight_loop_contents();
    }

    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
   
    
    ////////////////////////////////////
    // All your code goes below.
   
}