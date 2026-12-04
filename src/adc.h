#ifndef ADC_H
#define ADC_H

//adc.h 
#include <stdint.h>
#include <stdbool.h>

#define NUM_CHANNELS 4 //4 ch to sample 
#define SAMPLES_PER_CHANNEL 320 //pixel width of LCD screen 
#define ADC_BUF_LEN (NUM_CHANNELS * SAMPLES_PER_CHANNEL) //arr size for all 4 ch

extern uint16_t adc_raw_buf[ADC_BUF_LEN];

void init_adc_dma(float total_sample_rate_hz);
void adc_cap_start(void);
bool adc_cap_fin(void);

#endif