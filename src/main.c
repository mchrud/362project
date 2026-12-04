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


//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////


int main() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    // Initialize LCD
    stdio_init_all();
    display();
    
    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
   
    
    ////////////////////////////////////
    // All your code goes below.
   
}