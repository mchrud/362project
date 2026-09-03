#include <stdio.h>
#include "pico/stdlib.h"

//////////////////////////////////////////////////////////////////////////////

const char* username = "mchrudim";

//////////////////////////////////////////////////////////////////////////////

void autotest();

void init_outputs() {
    gpio_init(22);
    gpio_set_dir(22, GPIO_OUT);
    gpio_init(23);
    gpio_set_dir(23, GPIO_OUT);
    gpio_init(24);
    gpio_set_dir(24, GPIO_OUT);
    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);
    // fill in
}

void init_inputs() {
    // fill in
    gpio_init(21);
    gpio_init(26);
}

void init_keypad() {
    // fill in
}

int main() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    stdio_init_all();
    init_outputs();

    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
    // autotest();
    
    ////////////////////////////////////
    // All your code goes below.
    // while(true){
    //     sio_hw->gpio_set = 1ul << (22 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_set = 1ul << (23 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_set = 1ul << (24 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_set = 1ul << (25 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_clr = 1ul << (22 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_clr = 1ul << (23 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_clr = 1ul << (24 & 0x1fu);
    //     sleep_ms(500);
    //     sio_hw->gpio_clr = 1ul << (25 & 0x1fu);
    //     sleep_ms(500);
    // }
    
    // All your code goes above.
    ////////////////////////////////////

    // An infinite loop is necessary to 
    // ensure control flow remains with user.
    for(;;);

    // Never reached.
    return 0;
}