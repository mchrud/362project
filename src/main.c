#include <stdio.h>
#include "lcd.h"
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

    printf("Hi\n");
    sleep_ms(1000);
    printf("Hi\n");
    // Initialize LCD
    lcd_init();
    LCD_Setup();

    for(;;)
    {
        LCD_Clear(0x0000);
        sleep_ms(1000);
        printf("Hi\n");
        LCD_Clear(0xF800);
        sleep_ms(1000);
    }

    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
   
    
    ////////////////////////////////////
    // All your code goes below.
   
}