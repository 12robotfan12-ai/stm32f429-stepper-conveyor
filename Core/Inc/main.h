#ifndef MAIN_H
#define MAIN_H

#include "init.h"
#include "it_handlers.h"

/* Пределы и значения по умолчанию параметров конвейера */
#define SPEED_MIN_PCT       10U    /* Минимальная скорость, % */
#define SPEED_MAX_PCT       100U   /* Максимальная скорость, % (не выше 100%) */
#define SPEED_DEFAULT_PCT   80U    /* Скорость по умолчанию, % */
#define STEP_FREQ_PER_PCT   5U     /* 1% скорости = 5 полушагов/с (100% = 500 Гц) */

#define STEPS_MIN           200U   /* Минимальная длина перемещения, шагов */
#define STEPS_MAX           4096U  /* Максимальная длина перемещения (1 оборот = 4096 полушагов) */
#define STEPS_DEFAULT       1024U  /* Длина перемещения по умолчанию (90 градусов) */

#define STOP_TIME_MIN_MS    500U   /* Минимальная длительность остановки, мс */
#define STOP_TIME_MAX_MS    5000U  /* Максимальная длительность остановки, мс */
#define STOP_TIME_DEFAULT   1500U  /* Длительность остановки по умолчанию, мс (1.5 с) */

#define ADC_POT_CHANNEL     3U     /* Канал АЦП1: PA3 (CN9 пин 1, A0 -> ADC1_IN3) */
#define ADC_PERIOD_MS       20U    /* Период опроса потенциометра, мс */

/* Глобальные переменные состояния (отображаются в MCUViewer) */
extern volatile uint8_t  WorkMode;         /* 0 - непрерывный, 1 - позиционный */
extern volatile uint8_t  SettingsMode;     /* 0 - выкл, 1 - режим настройки */
extern volatile uint8_t  SettingsParam;    /* 1 - скорость, 2 - длина, 3 - время остановки */
extern volatile uint8_t  SystemEnabled;    /* 1 - система включена, 0 - выключена (B1) */
extern volatile uint8_t  MotorRunning;     /* 1 - двигатель вращается, 0 - остановлен */
extern volatile uint8_t  PosRunning;       /* 1 - идёт отработка шагов в позиционном режиме */

extern volatile uint8_t  SpeedPercent;     /* Заданная скорость, 10..100 % */
extern volatile uint16_t StepFreqHz;       /* Частота шагов TIM3, 50..500 Гц */
extern volatile uint16_t TargetSteps;      /* Заданное число шагов, 200..4096 */
extern volatile uint16_t StepsRemaining;   /* Оставшееся число шагов в позиционном режиме */
extern volatile uint16_t StopTimeMs;       /* Заданное время остановки по датчику, мс */

extern volatile uint16_t AdcRaw;           /* Усреднённое значение АЦП потенциометра (0..4095) */
extern volatile uint8_t  PirState;         /* Текущий сигнал PIR-датчика HC-SR501 (0/1) */
extern volatile uint8_t  ObjectStopActive; /* 1 - конвейер остановлен по датчику предмета */
extern volatile uint16_t StopTimerMs;      /* Обратный отсчёт времени остановки, мс */

extern volatile uint8_t  StepPhase;        /* Текущая фаза полушаговой коммутации (0..7) */
extern volatile uint32_t StepCount;        /* Общий счётчик сделанных шагов */

extern volatile uint8_t  Btn1Event;        /* Событие Кнопки 1 (PF0): 1 - короткое, 2 - длинное */
extern volatile uint8_t  Btn2Event;        /* Событие Кнопки 2 (PF1): 1 - короткое, 2 - длинное */
extern volatile uint8_t  BtnPowerEvent;    /* Событие кнопки B1 (PC13): 1 - перекл. Вкл/Выкл */
extern volatile uint8_t  AdcTickFlag;      /* Флаг запуска опроса АЦП каждые 20 мс */
extern volatile uint32_t SysTickMs;        /* Системный счётчик миллисекунд */

#endif
