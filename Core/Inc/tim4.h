#ifndef __TIM4_H
#define __TIM4_H
#include "main.h"

void PWM_Set_Freq(uint32_t freq_hz);
void open_close_mec(uint8_t sig);
void Motor_Run_Turns(float turns, uint32_t freq_hz);

#endif