#include "main.h"

/* Глобальные переменные состояния системы (наблюдаются в MCUViewer) */
volatile uint8_t  WorkMode = 0U;                  /* 0 - непрерывный, 1 - позиционный */
volatile uint8_t  SettingsMode = 0U;              /* 0 - настройка выкл, 1 - настройка вкл */
volatile uint8_t  SettingsParam = 1U;             /* 1 - скорость, 2 - длина, 3 - время остановки */
volatile uint8_t  SystemEnabled = 1U;             /* 1 - система активна, 0 - выключена (Кн.3 PF3) */
volatile uint8_t  MotorRunning = 0U;              /* 1 - двигатель вращается, 0 - остановлен */
volatile uint8_t  PosRunning = 0U;                /* 1 - выполняется перемещение в позиц. режиме */

volatile uint8_t  SpeedPercent = SPEED_DEFAULT_PCT; /* По умолчанию 80 %, не выше 100 % */
volatile uint16_t StepFreqHz = SPEED_DEFAULT_PCT * STEP_FREQ_PER_PCT; /* 400 Гц */
volatile uint16_t TargetSteps = STEPS_DEFAULT;    /* По умолчанию 1024 шага */
volatile uint16_t StepsRemaining = 0U;            /* Остаток шагов в позиционном режиме */
volatile uint16_t StopTimeMs = STOP_TIME_DEFAULT; /* По умолчанию 1500 мс (1.5 с) */

volatile uint16_t AdcRaw = 0U;                    /* Текущее значение АЦП потенциометра */
volatile uint8_t  PirState = 0U;                  /* Состояние PIR-датчика HC-SR501 */
volatile uint8_t  ObjectStopActive = 0U;          /* 1 - временная остановка по датчику */
volatile uint16_t StopTimerMs = 0U;               /* Остаток времени остановки, мс */

volatile uint8_t  StepPhase = 0U;                 /* Текущая фаза полушага (0..7) */
volatile uint32_t StepCount = 0U;                 /* Счётчик всех выполненных шагов */

volatile uint8_t  Btn1Event = 0U;                 /* 1 - короткое, 2 - длинное нажатие Кнопки 1 */
volatile uint8_t  Btn2Event = 0U;                 /* 1 - короткое, 2 - длинное нажатие Кнопки 2 */
volatile uint8_t  BtnPowerEvent = 0U;             /* 1 - нажатие 3-й кнопки Вкл/Выкл (PF3) */
volatile uint8_t  AdcTickFlag = 0U;               /* Флаг опроса АЦП (раз в 20 мс) */
volatile uint32_t SysTickMs = 0U;                 /* Счётчик миллисекунд */

/* Защёлка потенциометра: параметр меняется только после реального поворота ручки */
static uint16_t AdcAnchor = 0U;
static uint8_t  PotUnlocked = 0U;

/* Обновление светодиодной индикации на плате NUCLEO-F429ZI */
static void Update_LEDs(void)
{
    /* При программном выключении системы (Кн.3) все светодиоды полностью погашены */
    if (SystemEnabled == 0U)
    {
        LED_Set(1U, 0U);
        LED_Set(2U, 0U);
        LED_Set(3U, 0U);
        return;
    }

    /* LD1 (зелёный, PB0): горит в непрерывном режиме, мигает (2 Гц) при ходе в позиционном */
    if (MotorRunning == 1U)
    {
        if (WorkMode == 0U)
        {
            LED_Set(1U, 1U);
        }
        else
        {
            LED_Set(1U, ((SysTickMs / 250U) & 1U) ? 1U : 0U);
        }
    }
    else
    {
        LED_Set(1U, 0U);
    }

    /* LD2 (синий, PB7): индикация режима настройки и выбранного параметра */
    if (SettingsMode == 0U)
    {
        LED_Set(2U, 0U);
    }
    else if (SettingsParam == 1U)
    {
        LED_Set(2U, 1U); /* Параметр 1 (Скорость) — горит постоянно */
    }
    else if (SettingsParam == 2U)
    {
        LED_Set(2U, ((SysTickMs / 500U) & 1U) ? 1U : 0U); /* Параметр 2 (Длина) — мигает 1 Гц */
    }
    else
    {
        LED_Set(2U, ((SysTickMs / 125U) & 1U) ? 1U : 0U); /* Параметр 3 (Время ост.) — мигает 4 Гц */
    }

    /* LD3 (красный, PB14): горит при временном останове по датчику предмета HC-SR501 */
    LED_Set(3U, ObjectStopActive ? 1U : 0U);
}

int main(void)
{
    RCC_Ini();      /* Тактирование: HSE 8 МГц -> PLL 180 МГц */
    GPIO_Ini();     /* Настройка GPIO (PA3, PB0/7/14, PC9, PD4..7, PF0..3) */
    EXTI_ITR_Ini(); /* Внешние прерывания от кнопок PF0 (EXTI0) и PF1 (EXTI1) */
    ADC1_Ini();     /* АЦП1 (12 бит, канал 3 — потенциометр B10K на PA3) */
    TIM3_Ini();     /* Таймер TIM3 (генерация шагов шагового двигателя) */
    SysTick_Init(); /* Системный таймер 1 кГц (1 мс) */

    TIM3_SetStepFreq(StepFreqHz);
    AdcRaw = ADC1_ReadAvg(ADC_POT_CHANNEL);

    while (1)
    {
        /* 1. Обработка 3-й кнопки на макетке (PF3 / A3 — программное Вкл/Выкл системы) */
        if (BtnPowerEvent == 1U)
        {
            BtnPowerEvent = 0U;
            if (SystemEnabled == 1U)
            {
                SystemEnabled = 0U;
                SettingsMode = 0U;
                PosRunning = 0U;
                StepsRemaining = 0U;
                ObjectStopActive = 0U;
                StopTimerMs = 0U;
                MotorRunning = 0U;
                Btn1Event = 0U;
                Btn2Event = 0U;
                Stepper_Off();
            }
            else
            {
                Btn1Event = 0U;
                Btn2Event = 0U;
                SystemEnabled = 1U;
            }
        }

        /* Пока система выключена (SystemEnabled == 0): игнорируем все кнопки, АЦП и датчик,
         * гасим все светодиоды и обмотки мотора */
        if (SystemEnabled == 0U)
        {
            Btn1Event = 0U;
            Btn2Event = 0U;
            AdcTickFlag = 0U;
            MotorRunning = 0U;
            Stepper_Off();
            Update_LEDs();
            continue;
        }

        /* 2. Обработка Кнопки 1 (PF0) — режим настройки */
        if (Btn1Event != 0U)
        {
            uint8_t ev1 = Btn1Event;
            Btn1Event = 0U;

            if (ev1 == 2U)
            {
                /* Длинное нажатие: 1 сост. — включить настройку, 2 сост. — выключить настройку */
                if (SettingsMode == 0U)
                {
                    SettingsMode = 1U;
                    SettingsParam = 1U; /* При входе начинаем с 1-го состояния (скорость) */
                    AdcAnchor = AdcRaw; /* Фиксируем положение ручки до начала вращения */
                    PotUnlocked = 0U;
                }
                else
                {
                    SettingsMode = 0U;
                    PotUnlocked = 0U;
                }
            }
            else if (ev1 == 1U && SettingsMode == 1U)
            {
                /* Короткое нажатие в режиме настройки: 1 (скорость) -> 2 (длина) -> 3 (остановка) */
                SettingsParam++;
                if (SettingsParam > 3U)
                {
                    SettingsParam = 1U;
                }
                AdcAnchor = AdcRaw; /* Не перезаписываем новый параметр, пока не покрутят ручку */
                PotUnlocked = 0U;
            }
        }

        /* 3. Обработка Кнопки 2 (PF1) — рабочий режим и запуск позиционного перемещения */
        if (Btn2Event != 0U)
        {
            uint8_t ev2 = Btn2Event;
            Btn2Event = 0U;

            if (ev2 == 1U)
            {
                /* Короткое нажатие: 1 сост. — непрерывный режим, 2 сост. — позиционный режим */
                if (WorkMode == 0U)
                {
                    WorkMode = 1U;       /* Включаем позиционный режим */
                    PosRunning = 0U;     /* Конвейер останавливается и ждёт подачи шагов */
                    StepsRemaining = 0U;
                }
                else
                {
                    WorkMode = 0U;       /* Возврат в непрерывный режим */
                    PosRunning = 0U;
                    StepsRemaining = 0U;
                }
            }
            else if (ev2 == 2U)
            {
                /* Длинное нажатие: запустить отработку заданного числа шагов в позиционном режиме */
                if (WorkMode == 1U)
                {
                    NVIC_DisableIRQ(TIM3_IRQn);
                    StepsRemaining = TargetSteps;
                    PosRunning = 1U;
                    NVIC_EnableIRQ(TIM3_IRQn);
                }
            }
        }

        /* 4. Опрос потенциометра B10K через АЦП1 (раз в 20 мс) */
        if (AdcTickFlag == 1U)
        {
            AdcTickFlag = 0U;
            AdcRaw = ADC1_ReadAvg(ADC_POT_CHANNEL);

            /* Изменение выбранного параметра выполняется только в режиме настройки
             * и после реального сдвига ручки потенциометра (> 80 ед. АЦП) */
            if (SettingsMode == 1U)
            {
                if (PotUnlocked == 0U)
                {
                    int32_t diff = (int32_t)AdcRaw - (int32_t)AdcAnchor;
                    if (diff > 80 || diff < -80)
                    {
                        PotUnlocked = 1U;
                    }
                }

                if (PotUnlocked == 1U)
                {
                    if (SettingsParam == 1U)
                    {
                        /* 1 состояние: настройка скорости (10..100 %, не выше 100 %) */
                        uint16_t spd = SPEED_MIN_PCT +
                                       (uint16_t)(((uint32_t)AdcRaw * (SPEED_MAX_PCT - SPEED_MIN_PCT)) / 4095UL);
                        if (spd > SPEED_MAX_PCT)
                        {
                            spd = SPEED_MAX_PCT;
                        }
                        SpeedPercent = (uint8_t)spd;
                        StepFreqHz = (uint16_t)SpeedPercent * STEP_FREQ_PER_PCT;
                        TIM3_SetStepFreq(StepFreqHz);
                    }
                    else if (SettingsParam == 2U)
                    {
                        /* 2 состояние: настройка длины перемещения (200..4096 шагов) */
                        TargetSteps = STEPS_MIN +
                                      (uint16_t)(((uint32_t)AdcRaw * (STEPS_MAX - STEPS_MIN)) / 4095UL);
                    }
                    else if (SettingsParam == 3U)
                    {
                        /* 3 состояние: настройка длительности остановки (500..5000 мс) */
                        StopTimeMs = STOP_TIME_MIN_MS +
                                     (uint16_t)(((uint32_t)AdcRaw * (STOP_TIME_MAX_MS - STOP_TIME_MIN_MS)) / 4095UL);
                    }
                }
            }
        }

        /* 5. Формирование флага разрешения вращения двигателя */
        if (ObjectStopActive == 1U)
        {
            MotorRunning = 0U;
        }
        else if (WorkMode == 0U)
        {
            MotorRunning = 1U; /* Непрерывный режим */
        }
        else
        {
            MotorRunning = PosRunning; /* Позиционный режим */
        }

        /* 6. Обновление светодиодной индикации */
        Update_LEDs();
    }
}
