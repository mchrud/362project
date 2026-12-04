#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include "hardware/spi.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include <stdio.h>
#include "lcd.h"


//////////////////////////////////////////////////////////////////////////////

#define PIN_SDI    23
#define PIN_CS     21
#define PIN_SCK    22
#define PIN_DC     11
#define PIN_nRESET 20

#define LCD_SPI spi0

//

void init_spi_lcd() {
    gpio_set_function(PIN_CS, GPIO_FUNC_SIO);
    gpio_set_function(PIN_DC, GPIO_FUNC_SIO);
    gpio_set_function(PIN_nRESET, GPIO_FUNC_SIO);

    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_set_dir(PIN_DC, GPIO_OUT);
    gpio_set_dir(PIN_nRESET, GPIO_OUT);

    gpio_put(PIN_CS, 1); // CS high
    gpio_put(PIN_DC, 0); // DC low
    gpio_put(PIN_nRESET, 1); // nRESET high

    // initialize SPI1 with 48 MHz clock
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SDI, GPIO_FUNC_SPI);
    spi_init(LCD_SPI, 100 * 1000 * 1000);
    spi_set_format(LCD_SPI, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

//////////////////////////////////////////////////////////////////////////////


int main() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    // Initialize LCD
    stdio_init_all();

    init_spi_lcd();

    LCD_Setup();
    LCD_Clear(0xF000);

    
    
    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
   
    
    ////////////////////////////////////
    // All your code goes below.
   
}