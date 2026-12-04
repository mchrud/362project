#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include "adc.h"

// Ability to use SPI to save to an external SD card
// Constants for ports
const int SD_RX_PIN = 1;
const int SD_CS_PIN = 2;
const int SD_SCK_PIN = 3;
const int SD_TX_PIN = 4;

#define SD_INIT_FREQ 400000 // 400kHz, upper limit 
#define SD_SPI_FREQ 10000000 // 10MHz, faster transfer
#define SD_BLOCK_SIZE 512 // Number of bytes per SD block
#define SD_WAITING 2000 // Waiting time in ms (2sec)

static bool sd_ready = 0; // SD card not ready in the first stage
extern uint16_t adc_raw_buf[ADC_BUF_LEN]; // ADC buffer from adc.c

//Functions

// Initialize SPI between the Board and SD Card
void init_sd_spi(void)
{
    spi_init(spi0, SD_INIT_FREQ); // Init. SPI
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    // Initialize SPI GPIO pins
    gpio_set_function(SD_RX_PIN, GPIO_FUNC_SPI);
    gpio_set_function(SD_SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(SD_TX_PIN, GPIO_FUNC_SPI);

    gpio_pull_up(SD_RX_PIN); // To prevent the signal float

    gpio_init(SD_CS_PIN);
    gpio_set_dir(SD_CS_PIN, 1);
    gpio_put(SD_CS_PIN, 1); // Deactive for now
}

// Send and receive one byte of data through SPI
uint8_t sd_transfer(uint8_t send_data)
{
    uint8_t receive;

    // Sending data and recieve data to confirm its send, with 1btye (8bit)
    spi_write_read_blocking(spi0, &send_data, &receive, 1);

    return receive;
}

// Called when to stop using
void sd_stop(void)
{
    gpio_put(SD_CS_PIN, 1); // Deactive bc we are not using it
    sd_transfer(0xFF); // Give 8 dummy data for clock cycles purpose
}

// To check if the SD card is ready to use or not
bool sd_wait_ready(void)
{
    for (int i = 0; i < SD_WAITING; i++)
    {
        // Check if the SD card is ready
        if (sd_transfer(0xFF) == 0xFF)
        {
            return true;
        }

        sleep_ms(1);
    }

    return false; // SD card is not ready
}