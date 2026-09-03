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
    // Set input enable on, output disable off
    hw_write_masked(&pads_bank0_hw->io[21],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    // Zero all fields apart from fsel; we want this IO to do what the peripheral tells it.
    // This doesn't affect e.g. pullup/pulldown, as these are in pad controls.
    io_bank0_hw->io[21].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    // Remove pad isolation now that the correct peripheral is in control of the pad
    hw_clear_bits(&pads_bank0_hw->io[21], PADS_BANK0_GPIO0_ISO_BITS);

    sio_hw->gpio_oe_clr = 1ul << (21 & 0x1fu);
    // Set input enable on, output disable off
    hw_write_masked(&pads_bank0_hw->io[26],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    // Zero all fields apart from fsel; we want this IO to do what the peripheral tells it.
    // This doesn't affect e.g. pullup/pulldown, as these are in pad controls.
    io_bank0_hw->io[26].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    // Remove pad isolation now that the correct peripheral is in control of the pad
    hw_clear_bits(&pads_bank0_hw->io[26], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_clr = 1ul << (26 & 0x1fu);


}

void init_keypad() {
    // fill in
    hw_write_masked(&pads_bank0_hw->io[2],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[2].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[2], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_clr = 1ul << (2 & 0x1fu);

    hw_write_masked(&pads_bank0_hw->io[3],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[3].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[3], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_clr = 1ul << (3 & 0x1fu);
    
    hw_write_masked(&pads_bank0_hw->io[4],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[4].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[4], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_clr = 1ul << (4 & 0x1fu);

    hw_write_masked(&pads_bank0_hw->io[5],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[5].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[5], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_clr = 1ul << (5 & 0x1fu);

    hw_write_masked(&pads_bank0_hw->io[6],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[6].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[6], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_set = 1ul << (6 & 0x1fu);

    hw_write_masked(&pads_bank0_hw->io[7],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[7].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[7], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_set = 1ul << (7 & 0x1fu);

    hw_write_masked(&pads_bank0_hw->io[8],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[8].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[8], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_set = 1ul << (8 & 0x1fu);

    hw_write_masked(&pads_bank0_hw->io[9],
                   PADS_BANK0_GPIO0_IE_BITS,
                   PADS_BANK0_GPIO0_IE_BITS | PADS_BANK0_GPIO0_OD_BITS
    );
    io_bank0_hw->io[9].ctrl = GPIO_FUNC_SIO << IO_BANK0_GPIO0_CTRL_FUNCSEL_LSB;
    hw_clear_bits(&pads_bank0_hw->io[9], PADS_BANK0_GPIO0_ISO_BITS);
    sio_hw->gpio_oe_set = 1ul << (9 & 0x1fu);
}

int main() {
    // Configures our microcontroller to 
    // communicate over UART through the TX/RX pins
    stdio_init_all();
    init_outputs();
    init_inputs();
    init_keypad();

    // Leave commented until you actually need it.
    // // Can take significantly longer to upload code when uncommented.
    autotest();
    
    ////////////////////////////////////
    // All your code goes below.
    int COLS[] = {6,7,8,9};
    int ROWS[] = {2,3,4,5};
    while(true){
        for (int i = 0; i < 4; i++)
        {
            sio_hw->gpio_set = 1ul << (COLS[i] & 0x1fu);
            sleep_ms(10);
            if(sio_hw->gpio_in & (1u << ROWS[i]))
            {
                sio_hw->gpio_set = 1ul << ((25 - i) & 0x1fu);
            } else {
                sio_hw->gpio_clr = 1ul << ((25 - i) & 0x1fu);
            }
            sio_hw->gpio_clr = 1ul << (COLS[i] & 0x1fu);
        }
    }

    // while(true){
    //     if(sio_hw->gpio_in & (1u << 26))
    //     {
    //         sio_hw->gpio_clr = 1ul << (22 & 0x1fu);
    //         sio_hw->gpio_clr = 1ul << (23 & 0x1fu);
    //         sio_hw->gpio_clr = 1ul << (24 & 0x1fu);
    //         sio_hw->gpio_clr = 1ul << (25 & 0x1fu);
    //     }
    //     if(sio_hw->gpio_in & (1u << 21))
    //     {
    //         sio_hw->gpio_set = 1ul << (22 & 0x1fu);
    //         sio_hw->gpio_set = 1ul << (23 & 0x1fu);
    //         sio_hw->gpio_set = 1ul << (24 & 0x1fu);
    //         sio_hw->gpio_set = 1ul << (25 & 0x1fu);
    //     }
    //     sleep_ms(10);
    // }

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