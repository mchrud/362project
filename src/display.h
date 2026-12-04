#ifndef LCD_H
#define LCD_H

#include <stdint.h>

//display.h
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
void LCD_DrawWaveforms(void);

// Basic drawing functions

#endif
