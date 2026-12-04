#include "display.h"

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

// Ability to use SPI to display sampled waves to TFT LCD in real time
// Pins
#define LCD_RST  20
#define LCD_DC   21
#define LCD_CS   22
#define LCD_SCK  14
#define LCD_MOSI 15
#define LCD_BL   11

#define LCD_SPI spi1
#define SPI_SPEED 20000000

//

// Basic drawing functions
static void lcd_command(uint8_t command) 
{
    gpio_put(LCD_CS, 0);
    gpio_put(LCD_DC, 0);

    spi_write_blocking(LCD_SPI, &command, 1);

    gpio_put(LCD_CS, 1);
}

static void lcd_data(uint8_t data) 
{
    gpio_put(LCD_CS, 0);
    gpio_put(LCD_DC, 1);

    spi_write_blocking(LCD_SPI, &data, 1);

    gpio_put(LCD_CS, 1);
}

static void lcd_data_block(const uint8_t* data, size_t length) 
{
    gpio_put(LCD_CS, 0);
    gpio_put(LCD_DC, 1);

    spi_write_blocking(LCD_SPI, data, length);

    gpio_put(LCD_CS, 1);
}

static void lcd_set_window(uint16_t x0, uint16_t y0,uint16_t x1, uint16_t y1) 
{
    uint8_t data[4];

    // Column address
    lcd_command(0x2A);

    data[0] = x0 >> 8;
    data[1] = x0 & 0xFF;
    data[2] = x1 >> 8;
    data[3] = x1 & 0xFF;

    lcd_data_block(data, 4);

    // Page address
    lcd_command(0x2B);

    data[0] = y0 >> 8;
    data[1] = y0 & 0xFF;
    data[2] = y1 >> 8;
    data[3] = y1 & 0xFF;

    lcd_data_block(data, 4);

    // Begin writing pixels
    lcd_command(0x2C);
}

void lcd_init() 
{
    // Initialize SPI
    spi_init(LCD_SPI, SPI_SPEED);

    spi_set_format(LCD_SPI,8,SPI_CPOL_0,SPI_CPHA_0,SPI_MSB_FIRST);

    gpio_set_function(LCD_SCK, GPIO_FUNC_SPI);
    gpio_set_function(LCD_MOSI, GPIO_FUNC_SPI);

    // Initialize control pins
    const uint8_t pins[] = {LCD_CS, LCD_DC, LCD_RST, LCD_BL};

    for (int i = 0; i < 4; i++) 
    {
        gpio_init(pins[i]);
        gpio_set_dir(pins[i], GPIO_OUT);
    }

    gpio_put(LCD_CS, 1);
    gpio_put(LCD_BL, 0);

    // Hardware reset
    gpio_put(LCD_RST, 1);
    sleep_ms(10);

    gpio_put(LCD_RST, 0);
    sleep_ms(20);

    gpio_put(LCD_RST, 1);
    sleep_ms(120);

    // Software reset
    lcd_command(0x01);
    sleep_ms(120);

    // Exit sleep mode
    lcd_command(0x11);
    sleep_ms(120);

    // Set pixel format to RGB565
    lcd_command(0x3A);
    lcd_data(0x55);

    // Landscape orientation
    lcd_command(0x36);
    lcd_data(0x28);

    // Display inversion off
    lcd_command(0x20);

    // Normal display mode
    lcd_command(0x13);

    // Display on
    lcd_command(0x29);
    sleep_ms(20);

    // Enable backlight
    gpio_put(LCD_BL, 1);
}

void lcd_fill_rect(uint16_t x,uint16_t y,uint16_t width,uint16_t height,uint16_t color) 
{
    if (x >= LCD_WIDTH || y >= LCD_HEIGHT)
        return;

    if (width > LCD_WIDTH - x)
        width = LCD_WIDTH - x;

    if (height > LCD_HEIGHT - y)
        height = LCD_HEIGHT - y;

    if (width == 0 || height == 0)
        return;

    lcd_set_window(x, y,x + width - 1,y + height - 1);

    // RGB565 pixel buffer
    uint8_t buffer[512];

    for (int i = 0; i < 256; i++) 
    {
        buffer[i * 2]     = color >> 8;
        buffer[i * 2 + 1] = color & 0xFF;
    }

    uint32_t remaining = (uint32_t)width * height;

    while (remaining > 0) 
    {
        uint32_t count =
            remaining > 256 ? 256 : remaining;

        lcd_data_block(buffer, count * 2);

        remaining -= count;
    }
}

void lcd_fill_screen(uint16_t color) 
{
    lcd_fill_rect(0, 0,LCD_WIDTH,LCD_HEIGHT,color);
}

void lcd_draw_hline(uint16_t x, uint16_t y,uint16_t width, uint16_t color) 
{
    lcd_fill_rect(x, y, width, 1, color);
}

// Vertical line
void lcd_draw_vline(uint16_t x, uint16_t y,uint16_t height, uint16_t color) 
{
    lcd_fill_rect(x, y, 1, height, color);
}


//Functions

//