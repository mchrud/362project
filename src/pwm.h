#ifndef PWM_H
#define PWM_H

#include "pico/stdlib.h"
//pwm.h
/*-------------------------------------------------------------------------------------------------------------------*/
// PWM for Compartor

// Initialize PWM
void init_pwm(void);

// Update PWM Duty Cycle based on Voltage Input of Potentiometer
void update_pwm_duty_cycle(uint16_t ADC_value);

// Read PWM Potentiometer value from ADC Buffer (Avg)
uint16_t read_pwm_pot(void);

/*-------------------------------------------------------------------------------------------------------------------*/
// Objective 4: An ability to use PWM to produce 4 independent waveforms

// Initialize one independent PWM waveform
void init_pwm_waveform(uint gpio_pin, uint32_t freq, uint16_t duty_cycle);

// Initialize 4 independent PWM waveforms
void init_four_waveforms(void);

// Update duty cycle of an independent PWM waveform
void update_waveform_duty_cycle(uint pin, uint16_t duty_cycle);

#endif