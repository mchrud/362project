#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"

// Ability to use SPI to display sampled waves to TFT LCD in real time
// Constants for display ports

const int Xin = 21
const int Xout = 22
const int swclk = 24
const int sdi = 25
const int run = 26
const int backlight = 36

///

//Functions

//