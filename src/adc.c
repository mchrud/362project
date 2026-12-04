#include "adc.h"
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include <stdint.h> 
#include <stdbool.h> 


//adc.c 
// Ability to use ADC to sample 4 analog waves to be displayed in real time

uint16_t adc_raw_buf[ADC_BUF_LEN]; //each ADC snap is 12 bit num. this buf stores captures 
static int dma_chan; 
static dma_channel_config dma_cfg; 


void init_adc_dma (float total_sample_rate_hz) {
    adc_init(); // powers on the adc hardware 

    for(uint pin = 40; pin < 40 + NUM_CHANNELS; pin++){ // config pins as adc input (check that these r correct pin num)
        adc_gpio_init(pin);
    }

    adc_select_input(0); // first snap starts on ch 0 
    adc_set_round_robin(0x0F); // set bottom 4 channels to sample on round robin 

    adc_fifo_setup(true, true, 1, false, false); // en = true, DREQ = true, dreq thresh is 1, no err byte and no shift 

    //clk div
    //adc has 48 MHz clock. 1 snap every 96 ticks 
    // need to slow it down

    float clkdiv = (48000000.0f / total_sample_rate_hz) - 1.0f; //clkdiv formula solved for 
    if (clkdiv < 0.0f) clkdiv = 0.0f; // in case we have a num bigger than 48MHz
    adc_set_clkdiv(clkdiv); 

    //DMA setup 
    dma_chan = dma_claim_unused_channel(true); //get an unused channel 
    dma_cfg = dma_channel_get_default_config(dma_chan); // "clipboard" we use to write configs we want 
    channel_config_set_transfer_data_size(&dma_cfg, DMA_SIZE_16); //trans size
    channel_config_set_read_increment(&dma_cfg, false);  //no read increment
    channel_config_set_write_increment(&dma_cfg, true); //yes write increment, we have to incr move forward in buf every capture
    channel_config_set_dreq(&dma_cfg, DREQ_ADC); // DREQ setup -> pings DMA when adc finishes 


}


void adc_cap_start(void) { 

    adc_run(false); //stop convos and drain, this is to prep DMA first and THEN start it up 
    adc_fifo_drain(); 
    adc_select_input(0); 

    dma_channel_configure( //arm DMA 
        dma_chan, 
        &dma_cfg, 
        adc_raw_buf,
        &adc_hw->fifo, 
        ADC_BUF_LEN,
        true
    );

    adc_run(true);  // start ADC 


}


bool adc_cap_fin(void){
    if(!dma_channel_is_busy(dma_chan)){ // transfers are done, turn off adc since frame is ready 
        adc_run(false);
        return true;
    }

    return false; 


}

