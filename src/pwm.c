#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/dma.h"
#include "hardware/gpio.h"
#include "adc.h"

// Ability to use PWM to produce 4 independant waveforms
// Constants for ports
const int PWM_PIN_OUT = 15; // Based on the schematic, the GPIO for PWM output is 15
const int PWM_POT_CH = 1; // This is just assume we are using in CH1 then GPIO would be 41 in RP2350B board, 40 + CH#

#define PWM_FREQ 100000 // 100kHz
#define PWM_ADC_MAX 4095 // Maximum is 2^12 - 1 = 4095
#define SYS_CLK 150000000 // 150MHz
#define ADC_NUM_CH 4 // Based on adc.c, 0x0F

static uint pwm_slice; // PWM slice
static uint16_t pwm_top; // PWM counter value variable

extern uint16_t adc_raw_buf[ADC_BUF_LEN];
//Functions

// Initialize PWM
void init_pwm(void)
{
    // Configure GPIO pin for PWM
    gpio_set_function(PWM_PIN_OUT, GPIO_FUNC_PWM); // Set the PWM GPIO to output
    pwm_slice = pwm_gpio_to_slice_num(PWM_PIN_OUT); // variable pwm_slice control GPIO

    pwm_top = (SYS_CLK / PWM_FREQ) - 1; // Calculate the counter wrap value

    // Configure PWM
    pwm_config c = pwm_get_default_config();
    pwm_config_set_wrap(&c, pwm_top); // Set PWM counter wrap value to pwm_top
    pwm_init(pwm_slice, &c, false); // Initial PWM

    pwm_set_gpio_level(PWM_PIN_OUT, (pwm_top + 1) / 2); // Initial PWM with 50 percent duty cycle

    pwm_set_enabled(pwm_slice, true); // Enabled
}

// Update PWM Duty Cycle based on Voltage Input of Potentiometer
void update_pwm_duty_cycle(uint16_t ADC_value)
{
    uint16_t pwm_dc_value = (ADC_value * (pwm_top + 1)) / PWM_ADC_MAX; // Convert ADC value to PWM Level

    pwm_set_gpio_level(PWM_PIN_OUT, pwm_dc_value); // Update PWM Duty Cycle
}

// Read PWM Potentiometer value from ADC Buffer (Avg)
uint16_t read_pwm_pot(void)
{
    uint32_t sum = 0; // Store the PWM pot value
    int count = 0; // Count the number of time it store

    // Loop that run until its greater than ADC Buffer Length
    for(int i = PWM_POT_CH; i < ADC_BUF_LEN; i += ADC_NUM_CH)
    {
        // Sum and count
        sum += adc_raw_buf[i]; 
        count++;
    }

    return(sum / count); // Return the average ADC value of the potentiometer voltage
}