begin
 Инициализация RCC, GPIO, EXTI, ADC1, TIM3, SysTick;
 Установка начальной частоты TIM3 (400 Гц) и чтение АЦП;
 while Питание МК подано do
  begin
   if Нажата кнопка SB3 (BtnPowerEvent = 1) then
    begin
     Сбросить BtnPowerEvent;
     Переключить SystemEnabled (1 <-> 0);
     if SystemEnabled = 0 then
      Сбросить режимы, флаги и обесточить обмотки Stepper_Off;
    end;
   if SystemEnabled = 0 then
    begin
     Сбросить флаги кнопок и АЦП, Stepper_Off, Update_LEDs;
    end
   else
    begin
     Обработка кнопки SB1 (Настройка) и SB2 (Режим / Пуск);
     if Флаг опроса АЦП AdcTickFlag = 1 then
      Опрос потенциометра B10K и обновление выбранного параметра;
     if Останов по PIR (ObjectStopActive = 1) then
      MotorRunning := 0
     else
      if Непрерывный режим (WorkMode = 0) then
       MotorRunning := 1
      else
       MotorRunning := PosRunning;
     Обновить светодиоды Update_LEDs;
    end;
  end;
end.
