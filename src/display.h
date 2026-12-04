#ifndef LCD_H
#define LCD_H

#include <stdint.h>

// Display dimensions
#define LCD_WIDTH  320
#define LCD_HEIGHT 240

// RGB565 color definitions
#define BLACK   0x0000
#define WHITE   0xFFFF
#define RED     0xF800
#define GREEN   0x07E0
#define BLUE    0x001F

// LCD initialization
void lcd_init();

// Basic drawing functions
void lcd_draw_pixel(uint16_t x, uint16_t y, uint16_t color);

void lcd_fill_screen(uint16_t color);

void lcd_draw_hline(uint16_t x, uint16_t y,
                    uint16_t width, uint16_t color);

void lcd_draw_vline(uint16_t x, uint16_t y,
                    uint16_t height, uint16_t color);

// Rectangle drawing
void lcd_fill_rect(uint16_t x, uint16_t y,
                   uint16_t width, uint16_t height,
                   uint16_t color);

#endif
