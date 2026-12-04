#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"
#include <stdio.h>
#include "lcd.h"


//////////////////////////////////////////////////////////////////////////////

#define PIN_SDI    23
#define PIN_CS     21
#define PIN_SCK    22
#define PIN_DC     11
#define PIN_nRESET 20
#define GRID_COLOR  0x0320
#define AXIS_COLOR  0x07E0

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

void LCD_DrawOscilloscopeBackground(void)
{
    int x, y;

    // Clear screen
    LCD_Clear(BLACK);

    // Draw outer waveform border
    LCD_DrawRectangle(10, 40, 230, 270, AXIS_COLOR);

    // Draw vertical grid lines
    for (x = 30; x < 230; x += 20)
    {
        LCD_DrawLine(x, 40, x, 270, GRID_COLOR);
    }

    // Draw horizontal grid lines
    for (y = 60; y < 270; y += 20)
    {
        LCD_DrawLine(10, y, 230, y, GRID_COLOR);
    }

    // Draw brighter center axes
    LCD_DrawLine(120, 40, 120, 270, AXIS_COLOR);
    LCD_DrawLine(10, 155, 230, 155, AXIS_COLOR);

    // Draw screen border
    LCD_DrawRectangle(5, 5, 235, 315, WHITE);
}

#define WAVE_COLOR  0x07E0
#define WAVE_CENTER 155
#define WAVE_AMP    40

void LCD_DrawSineWave(void)
{
    const int8_t sineTable[32] = {
         0,  6, 12, 17, 22, 27, 30, 32,
        32, 32, 30, 27, 22, 17, 12,  6,
         0, -6,-12,-17,-22,-27,-30,-32,
       -32,-32,-30,-27,-22,-17,-12, -6
    };

    int x;
    int y1, y2;
    int index1, index2;

    for (x = 10; x < 229; x++)
    {
        index1 = ((x - 10) * 32 / 80) % 32;
        index2 = ((x + 1 - 10) * 32 / 80) % 32;

        y1 = WAVE_CENTER - (sineTable[index1] * WAVE_AMP / 32);
        y2 = WAVE_CENTER - (sineTable[index2] * WAVE_AMP / 32);

        LCD_DrawLine(x, y1, x + 1, y2, WAVE_COLOR);
    }
}



//////////////////////////////////////////////////////////////////////////////


void display() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    // Initialize LCD

    init_spi_lcd();

    LCD_Setup();
    LCD_Clear(0xF000);

    //Gen background
    LCD_DrawOscilloscopeBackground();
    LCD_DrawSineWave();
    
    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
   
    
    ////////////////////////////////////
    // All your code goes below.
   
}