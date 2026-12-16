begin
 Включить тактирование GPIOA, GPIOB, GPIOC, GPIOD, GPIOF;
 PA3 настроить как аналоговый вход ADC1_IN3 (B10K);
 PB0, PB7, PB14 настроить как выходы Push-Pull (LD1..LD3);
 Погасить светодиоды PB0, PB7, PB14 через GPIOB_BSRR;
 PD4..PD7 настроить как выходы Push-Pull (ULN2003 IN1..IN4);
 Вызвать Stepper_Off для обесточивания обмоток;
 PF0..PF3 настроить как входы с подтяжкой Pull-Down;
 PC9 настроить на альтернативную функцию AF0 (MCO2);
end.
