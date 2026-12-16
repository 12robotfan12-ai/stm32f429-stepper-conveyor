#ifndef INIT_H
#define INIT_H

#include "stm32f4xx.h"

/* Инициализация периферии микроконтроллера STM32F429ZI */
void RCC_Ini(void);
void GPIO_Ini(void);
void EXTI_ITR_Ini(void);
void SysTick_Init(void);
void ADC1_Ini(void);
void TIM3_Ini(void);

/* Вспомогательные функции работы с АЦП, таймером, шаговым двигателем и светодиодами */
uint16_t ADC1_Read(uint8_t channel);
uint16_t ADC1_ReadAvg(uint8_t channel);
void TIM3_SetStepFreq(uint16_t freq_hz);
void Stepper_ApplyPhase(uint8_t phase);
void Stepper_Off(void);
void LED_Set(uint8_t led_num, uint8_t state);

#endif
