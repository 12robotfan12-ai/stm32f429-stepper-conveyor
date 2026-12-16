#ifndef IT_HANDLERS_H
#define IT_HANDLERS_H

#include "main.h"

/* Временные параметры обработки кнопок (мс) */
#define BTN_LONG_PRESS_MS  1000U  /* Порог длинного нажатия: 1.0 с */
#define BTN_MIN_PRESS_MS   30U    /* Минимальное время нажатия (антидребезг) */
#define BTN_RELEASE_MS     80U    /* Подтверждение отпускания кнопки */
#define BTN_COOLDOWN_MS    120U   /* Защитная пауза после отпускания */

void EXTI0_IRQHandler(void);
void EXTI1_IRQHandler(void);
void SysTick_Handler(void);
void TIM3_IRQHandler(void);

#endif
