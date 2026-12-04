#include "adc.h"
#include "sd_helpers/ff.h"
#include <stdio.h> 
#include "sd.h"



#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"

// Ability to use SPI to save to an external SD card
// Constants for ports

#define SD_SPI spi1 
#define SD_MISO 8 // spi 1 RX (10k resistor from GPIO 8 to 8.8 v )
#define SD_CS 9 // gpio chip select 
#define SD_SCK 10 // spi1 clock 
#define SD_MOSI 11 //spi1 TX 

static FATFS fs_storage;  // from ff.h, notebook for the sd card
static bool sd_mounted = false; 

void init_spi_sdcard(void){ 
    //spi to 400,000 hz using spi 0 mode, 8bits, MSB first 
    spi_init(SD_SPI, 400000); 
    spi_set_format(SD_SPI, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST); 

    //SCK,MOSI, MISO as SPI 
    gpio_set_function(SD_SCK, GPIO_FUNC_SPI);
    gpio_set_function(SD_MOSI, GPIO_FUNC_SPI); 
    gpio_set_function(SD_MISO, GPIO_FUNC_SPI); 
    gpio_pull_up(SD_MISO); 

    //CS is configured manually and set to high 
    gpio_init(SD_CS); 
    gpio_set_dir(SD_CS, GPIO_OUT); 
    gpio_put(SD_CS, 1); 

}


void disable_sdcard(void){
    //CS high
    gpio_put(SD_CS, 1); 

    //give SPI some clock cycles to finish what its doing
    uint8_t dummy = 0XFF; 
    spi_write_blocking(SD_SPI, &dummy, 1); 

    //switch MOSI into high . releasing mosi line
    gpio_set_function(SD_MOSI, GPIO_FUNC_SIO); 
    gpio_set_dir(SD_MOSI, GPIO_OUT); 
    gpio_put(SD_MOSI, 1); 

}

void enable_sdcard(void){
gpio_set_function(SD_MOSI, GPIO_FUNC_SPI);  // take control of MOSI line, make it SPI again
gpio_put(SD_CS, 0); //hey sd card pay attention to SPI traffic 

}

void sdcard_io_high_speed(void){

    spi_set_baudrate(SD_SPI, 12000000); //crank up speed after startup 
}

void init_sdcard_io(void){
    //init pins to communicate w sd card
    init_spi_sdcard(); 
    disable_sdcard(); 

}


bool init_sd_card(void){ // wake up and mount the card 
    for (int attempt = 1; attempt<= 5; attempt ++){ // try 5 times to give power rails a second to settle 
        FRESULT fr = f_mount(&fs_storage, "", 1); // fmount is FATfs func that mounts SD card. fs storage hands notebook to us, "" means default drive and 1 means mount right now 

        if (fr == FR_OK){
            printf("mounted!");
            sd_mounted = true; 
            return true;
        }
        printf("not mounted :(: %d, %d", attempt, fr); 
        sleep_ms(200); 
    
    }
    return false; 
}






bool sd_save_waveforms( const char *filename){
    if(!sd_mounted && !init_sd_card()){ // double check the card is mounted 
        return false;
    }

    FIL fil; // creates new file with whatever name is passed 
    if(f_open(&fil, filename, FA_WRITE | FA_CREATE_ALWAYS) != FR_OK){ // open for writing or if name already exists, erase and start fresh 
        printf("didnt open %s", filename); 
        return false;
    }

    f_puts("sample,ch0_v, ch1_v, ch2_v, ch3_v\n",&fil); 
    //write a plain string into file, columns of spreadsheet 

    //unpack adc_raw_buf 
    //stored like 0,1,2,3 (sample0) 0,1,2,3 (sample 1)

    for(uint i = 0; i< SAMPLES_PER_CHANNEL; i++){ 
        int mv0 = (adc_raw_buf[i*4+0] * 3300) / 4095; // raw sample jumps through groups of 4 , 0 is ch0 1 is ch 1 etc
        // * 3300 / 4095 converts adc raw num to mv (3.3v is 3300 mv)
        //DMA bug holds 12 bit integer 0-4095, multiply this by 33000 and divide by 4095 turns it into mV
        int mv1 = (adc_raw_buf[i*4+1] * 3300) / 4095;
        int mv2 = (adc_raw_buf[i*4+2] * 3300) / 4095;
        int mv3 = (adc_raw_buf[i*4+3] * 3300) / 4095;

        //we have the raw numbers, now we need to write them 
        //f_printf doesnt support dec, example 1650 mv / 1000 is 1, and 1650 % 1000 is 650 
        //%d.%03d prints dot between. 03 prevents leading 0s dropped 
        //if <0 we run out of disk space , close file and abort 
        if (   f_printf(&fil,"%u,%d.%03d,%d.%03d,%d.%03d,%d.%03d\n",i, //commas create new col in CSV and \n drops to next row u prints index cols followed by 4 channel voltages and then new line 
            mv0 / 1000, mv0 % 1000, 
            mv1 / 1000, mv1 % 1000, 
            mv2 / 1000, mv2 % 1000, 
            mv3 / 1000, mv3 % 1000) < 0){ 

                printf("write failed at %u\n", i); 
                f_close(&fil);
                return false;
            }


    }

    f_close(&fil);
    printf("saved %s\n", filename); 
    return true; 

    // call in main using sd_save_waveforms("WAVES.CSV");





}