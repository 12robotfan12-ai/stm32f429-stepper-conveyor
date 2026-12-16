#include "it_handlers.h"

/* Служебные переменные для Кнопки 1 (PF0 — Настройка) */
static uint8_t Btn1Tracking = 0U;
static uint8_t Btn1LongDone = 0U;
static uint16_t Btn1HoldTime = 0U;
static uint16_t Btn1ReleaseCount = 0U;
static uint16_t Btn1Cooldown = 0U;

/* Служебные переменные для Кнопки 2 (PF1 — Рабочий режим) */
static uint8_t Btn2Tracking = 0U;
static uint8_t Btn2LongDone = 0U;
static uint16_t Btn2HoldTime = 0U;
static uint16_t Btn2ReleaseCount = 0U;
static uint16_t Btn2Cooldown = 0U;

/* Служебные переменные для встроенной кнопки B1 (PC13 — Вкл/Выкл системы) */
static uint8_t B1StatePrev = 0U;
static uint16_t B1Debounce = 0U;

/* Предыдущее состояние PIR-датчика HC-SR501 (PF2) для выделения переднего фронта */
static uint8_t PirPrev = 0U;

/* Счётчик для периодического запуска чтения АЦП */
static uint16_t AdcCounter = 0U;

/* Обработчик прерывания Кнопки 1 (PF0 — передний фронт) */
void EXTI0_IRQHandler(void)
{
    SET_BIT(EXTI->PR, EXTI_PR_PR0);

    if (Btn1Tracking == 0U && Btn1Cooldown == 0U)
    {
        Btn1Tracking = 1U;
        Btn1LongDone = 0U;
        Btn1HoldTime = 0U;
        Btn1ReleaseCount = 0U;
    }
}

/* Обработчик прерывания Кнопки 2 (PF1 — передний фронт) */
void EXTI1_IRQHandler(void)
{
    SET_BIT(EXTI->PR, EXTI_PR_PR1);

    if (Btn2Tracking == 0U && Btn2Cooldown == 0U)
    {
        Btn2Tracking = 1U;
        Btn2LongDone = 0U;
        Btn2HoldTime = 0U;
        Btn2ReleaseCount = 0U;
    }
}

/* Системный таймер SysTick — вызывается каждую 1 мс */
void SysTick_Handler(void)
{
    SysTickMs++;

    /* 1. Периодический флаг опроса потенциометра (каждые 20 мс) */
    AdcCounter++;
    if (AdcCounter >= ADC_PERIOD_MS)
    {
        AdcCounter = 0U;
        AdcTickFlag = 1U;
    }

    /* 2. Обработка Кнопки 1 (PF0): короткое / длинное нажатие */
    if (Btn1Cooldown > 0U)
    {
        Btn1Cooldown--;
    }
    if (Btn1Tracking == 1U)
    {
        if (READ_BIT(GPIOF->IDR, GPIO_IDR_ID0) != 0U)
        {
            Btn1ReleaseCount = 0U;
            if (Btn1HoldTime < 5000U)
            {
                Btn1HoldTime++;
            }
            /* Длинное нажатие срабатывает сразу при достижении 1.0 с */
            if (Btn1HoldTime >= BTN_LONG_PRESS_MS && Btn1LongDone == 0U)
            {
                Btn1LongDone = 1U;
                Btn1Event = 2U;
            }
        }
        else
        {
            Btn1ReleaseCount++;
            if (Btn1ReleaseCount >= BTN_RELEASE_MS)
            {
                Btn1Tracking = 0U;
                Btn1Cooldown = BTN_COOLDOWN_MS;
                if (Btn1LongDone == 0U && Btn1HoldTime >= BTN_MIN_PRESS_MS)
                {
                    Btn1Event = 1U; /* Короткое нажатие */
                }
            }
        }
    }

    /* 3. Обработка Кнопки 2 (PF1): короткое / длинное нажатие */
    if (Btn2Cooldown > 0U)
    {
        Btn2Cooldown--;
    }
    if (Btn2Tracking == 1U)
    {
        if (READ_BIT(GPIOF->IDR, GPIO_IDR_ID1) != 0U)
        {
            Btn2ReleaseCount = 0U;
            if (Btn2HoldTime < 5000U)
            {
                Btn2HoldTime++;
            }
            /* Длинное нажатие срабатывает сразу при достижении 1.0 с */
            if (Btn2HoldTime >= BTN_LONG_PRESS_MS && Btn2LongDone == 0U)
            {
                Btn2LongDone = 1U;
                Btn2Event = 2U;
            }
        }
        else
        {
            Btn2ReleaseCount++;
            if (Btn2ReleaseCount >= BTN_RELEASE_MS)
            {
                Btn2Tracking = 0U;
                Btn2Cooldown = BTN_COOLDOWN_MS;
                if (Btn2LongDone == 0U && Btn2HoldTime >= BTN_MIN_PRESS_MS)
                {
                    Btn2Event = 1U; /* Короткое нажатие */
                }
            }
        }
    }

    /* 4. Опрос внешней 3-й кнопки (PF3 / CN9 пин 7, A3 — Вкл/Выкл системы) */
    uint8_t b1_now = (READ_BIT(GPIOF->IDR, GPIO_IDR_ID3) != 0U) ? 1U : 0U;
    if (b1_now != B1StatePrev)
    {
        B1Debounce++;
        if (B1Debounce >= BTN_MIN_PRESS_MS)
        {
            B1Debounce = 0U;
            B1StatePrev = b1_now;
            if (b1_now == 1U)
            {
                BtnPowerEvent = 1U;
            }
        }
    }
    else
    {
        B1Debounce = 0U;
    }

    /* 5. Опрос PIR-датчика HC-SR501 (PF2) и детекция переднего фронта 0 -> 1 */
    uint8_t pir_now = (READ_BIT(GPIOF->IDR, GPIO_IDR_ID2) != 0U) ? 1U : 0U;
    PirState = pir_now;

    /* При попадании предмета в зону датчика (передний фронт 0 -> 1) останавливаем конвейер */
    if (pir_now == 1U && PirPrev == 0U)
    {
        if (SystemEnabled == 1U && ObjectStopActive == 0U &&
            (WorkMode == 0U || PosRunning == 1U))
        {
            ObjectStopActive = 1U;
            StopTimerMs = StopTimeMs;
        }
    }
    PirPrev = pir_now;

    /* 6. Обратный отсчёт длительности остановки по датчику предмета */
    if (ObjectStopActive == 1U)
    {
        if (StopTimerMs > 0U)
        {
            StopTimerMs--;
        }
        if (StopTimerMs == 0U)
        {
            ObjectStopActive = 0U;
        }
    }
}

/* Обработчик таймера TIM3 — генерация шагов шагового двигателя 28BYJ-48 */
void TIM3_IRQHandler(void)
{
    if (READ_BIT(TIM3->SR, TIM_SR_UIF) != 0U)
    {
        CLEAR_BIT(TIM3->SR, TIM_SR_UIF);

        if (MotorRunning == 1U)
        {
            if (WorkMode == 1U)
            {
                /* Позиционный режим: выполняем ровно StepsRemaining шагов */
                if (StepsRemaining > 0U)
                {
                    StepPhase = (StepPhase + 1U) & 7U;
                    Stepper_ApplyPhase(StepPhase);
                    StepCount++;
                    StepsRemaining--;

                    if (StepsRemaining == 0U)
                    {
                        PosRunning = 0U;
                        MotorRunning = 0U;
                        Stepper_Off();
                    }
                }
                else
                {
                    PosRunning = 0U;
                    MotorRunning = 0U;
                    Stepper_Off();
                }
            }
            else
            {
                /* Непрерывный режим: постоянное движение */
                StepPhase = (StepPhase + 1U) & 7U;
                Stepper_ApplyPhase(StepPhase);
                StepCount++;
            }
        }
        else
        {
            /* Двигатель остановлен — снимаем питание с обмоток */
            Stepper_Off();
        }
    }
}
