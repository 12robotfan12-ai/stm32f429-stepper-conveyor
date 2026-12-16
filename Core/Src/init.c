#include "init.h"

/* Таблица полушаговой коммутации (8 фаз) для 28BYJ-48 + ULN2003:
 * порядок столбцов: {IN1 (PD7), IN2 (PD6), IN3 (PD5), IN4 (PD4)} */
static const uint8_t StepSeq[8][4] = {
    {1U, 0U, 0U, 0U},
    {1U, 1U, 0U, 0U},
    {0U, 1U, 0U, 0U},
    {0U, 1U, 1U, 0U},
    {0U, 0U, 1U, 0U},
    {0U, 0U, 1U, 1U},
    {0U, 0U, 0U, 1U},
    {1U, 0U, 0U, 1U}};

void RCC_Ini(void)
{
    /* 1. Сброс регистров RCC в исходное состояние */
    MODIFY_REG(RCC->CR, RCC_CR_HSITRIM, 0x80U);
    CLEAR_REG(RCC->CFGR);
    while (READ_BIT(RCC->CFGR, RCC_CFGR_SWS) != RESET)
    {
    }

    CLEAR_BIT(RCC->CR, RCC_CR_PLLON);
    while (READ_BIT(RCC->CR, RCC_CR_PLLRDY) != RESET)
    {
    }

    CLEAR_BIT(RCC->CR, RCC_CR_HSEON | RCC_CR_CSSON);
    while (READ_BIT(RCC->CR, RCC_CR_HSERDY) != RESET)
    {
    }

    CLEAR_BIT(RCC->CR, RCC_CR_HSEBYP);

    /* 2. Запуск внешнего кварцевого резонатора HSE (8 МГц) */
    SET_BIT(RCC->CR, RCC_CR_HSEON);
    while (READ_BIT(RCC->CR, RCC_CR_HSERDY) == RESET)
    {
    }
    SET_BIT(RCC->CR, RCC_CR_CSSON);

    /* 3. Настройка PLL на 180 МГц:
     * HSE (8 МГц) / PLLM (4) = 2 МГц -> * PLLN (180) = 360 МГц -> / PLLP (2) = 180 МГц */
    CLEAR_REG(RCC->PLLCFGR);
    SET_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLSRC_HSE);
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLM, RCC_PLLCFGR_PLLM_2); /* PLLM = 4 */
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLN_Msk,
               RCC_PLLCFGR_PLLN_2 | RCC_PLLCFGR_PLLN_4 | RCC_PLLCFGR_PLLN_5 | RCC_PLLCFGR_PLLN_7); /* PLLN = 180 */
    CLEAR_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLP_Msk);                                                 /* PLLP = 2 */
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLQ, RCC_PLLCFGR_PLLQ_3);                                /* PLLQ = 8 */

    SET_BIT(RCC->CR, RCC_CR_PLLON);
    while (READ_BIT(RCC->CR, RCC_CR_PLLRDY) == RESET)
    {
    }

    /* 4. Задержка Flash-памяти (5 циклов ожидания для 180 МГц) */
    MODIFY_REG(FLASH->ACR, FLASH_ACR_LATENCY, FLASH_ACR_LATENCY_5WS);

    /* 5. Предделители шин AHB, APB1, APB2 и выход MCO2 (PC9) */
    MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, RCC_CFGR_HPRE_DIV1);      /* AHB  = 180 МГц */
    MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE1, RCC_CFGR_PPRE1_DIV4);    /* APB1 = 45 МГц (TIM3 = 90 МГц) */
    MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE2, RCC_CFGR_PPRE2_DIV2);    /* APB2 = 90 МГц (ADC1 /4 = 22.5 МГц) */
    MODIFY_REG(RCC->CFGR, RCC_CFGR_MCO2PRE, RCC_CFGR_MCO2PRE_Msk); /* MCO2 = SYSCLK / 5 = 36 МГц */
    CLEAR_BIT(RCC->CFGR, RCC_CFGR_MCO2);                           /* Источник MCO2 -> SYSCLK */

    /* 6. Переключение системного тактирования на PLL */
    MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, RCC_CFGR_SW_PLL);
    while (READ_BIT(RCC->CFGR, RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
    {
    }
}

void GPIO_Ini(void)
{
    /* 1. Включение тактирования портов GPIOA, GPIOB, GPIOC, GPIOD и GPIOF */
    SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN |
                              RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_GPIODEN |
                              RCC_AHB1ENR_GPIOFEN);

    /* 2. PA3 (CN9 пин 1, A0) -> аналоговый вход ADC1_IN3 для потенциометра B10K */
    MODIFY_REG(GPIOA->MODER, GPIO_MODER_MODER3, GPIO_MODER_MODER3);
    CLEAR_BIT(GPIOA->PUPDR, GPIO_PUPDR_PUPD3);

    /* 3. Встроенные светодиоды платы Nucleo (PB0 - зелёный, PB7 - синий, PB14 - красный) */
    CLEAR_BIT(GPIOB->MODER, GPIO_MODER_MODER0 | GPIO_MODER_MODER7 | GPIO_MODER_MODER14);
    SET_BIT(GPIOB->MODER, GPIO_MODER_MODER0_0 | GPIO_MODER_MODER7_0 | GPIO_MODER_MODER14_0);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT_0 | GPIO_OTYPER_OT_7 | GPIO_OTYPER_OT_14);
    SET_BIT(GPIOB->OSPEEDR, GPIO_OSPEEDER_OSPEEDR0_0 | GPIO_OSPEEDER_OSPEEDR7_0 | GPIO_OSPEEDER_OSPEEDR14_0);
    CLEAR_BIT(GPIOB->PUPDR, GPIO_PUPDR_PUPD0 | GPIO_PUPDR_PUPD7 | GPIO_PUPDR_PUPD14);
    WRITE_REG(GPIOB->BSRR, GPIO_BSRR_BR0 | GPIO_BSRR_BR7 | GPIO_BSRR_BR14);

    /* 4. Выходы драйвера шагового двигателя ULN2003: PD7 (IN1), PD6 (IN2), PD5 (IN3), PD4 (IN4) */
    CLEAR_BIT(GPIOD->MODER, GPIO_MODER_MODER4 | GPIO_MODER_MODER5 | GPIO_MODER_MODER6 | GPIO_MODER_MODER7);
    SET_BIT(GPIOD->MODER, GPIO_MODER_MODER4_0 | GPIO_MODER_MODER5_0 | GPIO_MODER_MODER6_0 | GPIO_MODER_MODER7_0);
    CLEAR_BIT(GPIOD->OTYPER, GPIO_OTYPER_OT_4 | GPIO_OTYPER_OT_5 | GPIO_OTYPER_OT_6 | GPIO_OTYPER_OT_7);
    SET_BIT(GPIOD->OSPEEDR, GPIO_OSPEEDER_OSPEEDR4_0 | GPIO_OSPEEDER_OSPEEDR5_0 |
                                GPIO_OSPEEDER_OSPEEDR6_0 | GPIO_OSPEEDER_OSPEEDR7_0);
    CLEAR_BIT(GPIOD->PUPDR, GPIO_PUPDR_PUPD4 | GPIO_PUPDR_PUPD5 | GPIO_PUPDR_PUPD6 | GPIO_PUPDR_PUPD7);
    Stepper_Off();

    /* 5. Внешние кнопки PF0 (Кн.1), PF1 (Кн.2), PF3 (Кн.3 Вкл/Выкл) и PIR PF2 -> вход с Pull-Down */
    CLEAR_BIT(GPIOF->MODER, GPIO_MODER_MODER0 | GPIO_MODER_MODER1 | GPIO_MODER_MODER2 | GPIO_MODER_MODER3);
    CLEAR_BIT(GPIOF->PUPDR, GPIO_PUPDR_PUPD0 | GPIO_PUPDR_PUPD1 | GPIO_PUPDR_PUPD2 | GPIO_PUPDR_PUPD3);
    SET_BIT(GPIOF->PUPDR, GPIO_PUPDR_PUPD0_1 | GPIO_PUPDR_PUPD1_1 | GPIO_PUPDR_PUPD2_1 | GPIO_PUPDR_PUPD3_1);

    /* 6. Вывод тактовой частоты MCO2 на PC9 (CN8 пин 4) для контроля осциллографом */
    CLEAR_BIT(GPIOC->MODER, GPIO_MODER_MODER9);
    SET_BIT(GPIOC->MODER, GPIO_MODER_MODER9_1);
    SET_BIT(GPIOC->OSPEEDR, GPIO_OSPEEDER_OSPEEDR9);
    MODIFY_REG(GPIOC->AFR[1], GPIO_AFRH_AFSEL9_Msk, 0x0U);
}

void EXTI_ITR_Ini(void)
{
    /* Включение тактирования контроллера SYSCFG */
    SET_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN);

    /* Подключение линий EXTI0 -> PF0 (Кнопка 1) и EXTI1 -> PF1 (Кнопка 2) */
    MODIFY_REG(SYSCFG->EXTICR[0],
               SYSCFG_EXTICR1_EXTI0_Msk | SYSCFG_EXTICR1_EXTI1_Msk,
               SYSCFG_EXTICR1_EXTI0_PF | SYSCFG_EXTICR1_EXTI1_PF);

    /* Прерывание по переднему фронту (нажатие); отпускание и длительность измеряет SysTick */
    SET_BIT(EXTI->IMR, EXTI_IMR_MR0 | EXTI_IMR_MR1);
    SET_BIT(EXTI->RTSR, EXTI_RTSR_TR0 | EXTI_RTSR_TR1);
    CLEAR_BIT(EXTI->FTSR, EXTI_FTSR_TR0 | EXTI_FTSR_TR1);

    NVIC_SetPriority(EXTI0_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 1, 0));
    NVIC_EnableIRQ(EXTI0_IRQn);

    NVIC_SetPriority(EXTI1_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 1, 1));
    NVIC_EnableIRQ(EXTI1_IRQn);
}

void SysTick_Init(void)
{
    CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);
    SET_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);
    SET_BIT(SysTick->CTRL, SysTick_CTRL_CLKSOURCE_Msk);

    /* 180 МГц / 180 000 = 1 кГц -> прерывание каждую 1 мс */
    MODIFY_REG(SysTick->LOAD, SysTick_LOAD_RELOAD_Msk, 179999U << SysTick_LOAD_RELOAD_Pos);
    CLEAR_REG(SysTick->VAL);

    SET_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);
}

void ADC1_Ini(void)
{
    /* 1. Включение тактирования ADC1 (шина APB2 = 90 МГц) */
    SET_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN);

    /* 2. Предделитель АЦП /4 (ADCPRE = 01b): 90 МГц / 4 = 22.5 МГц <= 36 МГц */
    MODIFY_REG(ADC->CCR, ADC_CCR_ADCPRE, ADC_CCR_ADCPRE_0);

    /* 3. CR1: разрешение 12 бит (RES = 00b), режим сканирования выключен (SCAN = 0) */
    CLEAR_REG(ADC1->CR1);
    CLEAR_BIT(ADC1->CR1, ADC_CR1_RES | ADC_CR1_SCAN);

    /* 4. CR2: выравнивание вправо (ALIGN = 0), одиночный режим (CONT = 0), EOCS = 1 */
    CLEAR_REG(ADC1->CR2);
    SET_BIT(ADC1->CR2, ADC_CR2_EOCS);

    /* 5. Время выборки для канала 3 (PA3): 84 такта ADCCLK (SMP3 = 100b) для B10K */
    MODIFY_REG(ADC1->SMPR2, ADC_SMPR2_SMP3, ADC_SMPR2_SMP3_2);

    /* 6. Длина регулярной последовательности = 1 преобразование (L = 0000b), канал 3 первым */
    CLEAR_REG(ADC1->SQR1);
    CLEAR_REG(ADC1->SQR3);
    MODIFY_REG(ADC1->SQR3, ADC_SQR3_SQ1, (3U << ADC_SQR3_SQ1_Pos));

    /* 7. Включение АЦП (ADON = 1) */
    SET_BIT(ADC1->CR2, ADC_CR2_ADON);
}

uint16_t ADC1_Read(uint8_t channel)
{
    /* Сброс флага переполнения OVR в регистре статуса SR, если он установлен */
    if (READ_BIT(ADC1->SR, ADC_SR_OVR) != 0U)
    {
        CLEAR_BIT(ADC1->SR, ADC_SR_OVR);
    }

    /* Программный запуск преобразования и ожидание флага готовности EOC */
    SET_BIT(ADC1->CR2, ADC_CR2_SWSTART);
    while (READ_BIT(ADC1->SR, ADC_SR_EOC) == 0U)
    {
    }

    return (uint16_t)READ_REG(ADC1->DR);
}

uint16_t ADC1_ReadAvg(uint8_t channel)
{
    uint32_t sum = 0U;
    for (uint8_t i = 0U; i < 8U; i++)
    {
        sum += ADC1_Read(channel);
    }
    return (uint16_t)(sum >> 3);
}

void TIM3_Ini(void)
{
    /* 1. Включение тактирования TIM3 (APB1 = 45 МГц -> TIM3CLK = 90 МГц) */
    SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM3EN);

    /* 2. Предделитель PSC = 90 - 1 -> частота счётчика 1 МГц (1 тик = 1 мкс) */
    TIM3->PSC = 90U - 1U;

    /* 3. Начальный период для 80% скорости (400 Гц -> период 2500 мкс) */
    TIM3->ARR = 2500U - 1U;

    /* 4. Включаем буферизацию ARR (ARPE = 1) для безопасной смены скорости «на лету» */
    SET_BIT(TIM3->CR1, TIM_CR1_ARPE);

    /* 5. Загружаем PSC и ARR в теневые регистры и сбрасываем флаг UIF */
    TIM3->EGR = TIM_EGR_UG;
    CLEAR_BIT(TIM3->SR, TIM_SR_UIF);

    /* 6. Разрешаем прерывание по переполнению (UIE) и настраиваем NVIC */
    SET_BIT(TIM3->DIER, TIM_DIER_UIE);
    NVIC_SetPriority(TIM3_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 0, 0));
    NVIC_EnableIRQ(TIM3_IRQn);

    /* 7. Запускаем счётчик таймера */
    SET_BIT(TIM3->CR1, TIM_CR1_CEN);
}

void TIM3_SetStepFreq(uint16_t freq_hz)
{
    uint32_t period_us;
    if (freq_hz < 20U)
    {
        freq_hz = 20U;
    }
    period_us = 1000000UL / (uint32_t)freq_hz;
    if (period_us > 65535UL)
    {
        period_us = 65535UL;
    }
    TIM3->ARR = (uint16_t)(period_us - 1UL);
}

void Stepper_ApplyPhase(uint8_t phase)
{
    uint32_t bsrr = 0U;
    phase &= 7U;

    bsrr |= StepSeq[phase][0] ? GPIO_BSRR_BS7 : GPIO_BSRR_BR7; /* IN1 -> PD7 */
    bsrr |= StepSeq[phase][1] ? GPIO_BSRR_BS6 : GPIO_BSRR_BR6; /* IN2 -> PD6 */
    bsrr |= StepSeq[phase][2] ? GPIO_BSRR_BS5 : GPIO_BSRR_BR5; /* IN3 -> PD5 */
    bsrr |= StepSeq[phase][3] ? GPIO_BSRR_BS4 : GPIO_BSRR_BR4; /* IN4 -> PD4 */

    WRITE_REG(GPIOD->BSRR, bsrr);
}

void Stepper_Off(void)
{
    /* Обесточиваем все 4 обмотки, чтобы двигатель не грелся при остановке */
    WRITE_REG(GPIOD->BSRR, GPIO_BSRR_BR4 | GPIO_BSRR_BR5 | GPIO_BSRR_BR6 | GPIO_BSRR_BR7);
}

void LED_Set(uint8_t led_num, uint8_t state)
{
    switch (led_num)
    {
    case 1U: /* LD1 зелёный (PB0) */
        WRITE_REG(GPIOB->BSRR, state ? GPIO_BSRR_BS0 : GPIO_BSRR_BR0);
        break;
    case 2U: /* LD2 синий (PB7) */
        WRITE_REG(GPIOB->BSRR, state ? GPIO_BSRR_BS7 : GPIO_BSRR_BR7);
        break;
    case 3U: /* LD3 красный (PB14) */
        WRITE_REG(GPIOB->BSRR, state ? GPIO_BSRR_BS14 : GPIO_BSRR_BR14);
        break;
    default:
        break;
    }
}
