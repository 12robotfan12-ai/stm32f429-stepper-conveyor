begin
 if Есть событие кнопки SB1 (Btn1Event <> 0) then
  begin
   Сохранить ev1 и сбросить Btn1Event;
   if Длинное нажатие SB1 (ev1 = 2) then
    begin
     if SettingsMode = 0 then
      begin
       SettingsMode := 1, SettingsParam := 1;
       AdcAnchor := AdcRaw, PotUnlocked := 0;
      end
     else
      begin
       SettingsMode := 0, PotUnlocked := 0;
      end;
    end
   else
    if Короткое SB1 в настройке (ev1 = 1 и SettingsMode = 1) then
     begin
      SettingsParam := SettingsParam + 1 (цикл 1..3);
      AdcAnchor := AdcRaw, PotUnlocked := 0;
     end;
  end;
 if Есть событие кнопки SB2 (Btn2Event <> 0) then
  begin
   Сохранить ev2 и сбросить Btn2Event;
   if Короткое нажатие SB2 (ev2 = 1) then
    begin
     Переключить WorkMode (0 <-> 1);
     PosRunning := 0, StepsRemaining := 0;
    end
   else
    if Длинное SB2 в позиционном режиме (ev2 = 2 и WorkMode = 1) then
     begin
      Запретить TIM3_IRQn;
      StepsRemaining := TargetSteps, PosRunning := 1;
      Разрешить TIM3_IRQn;
     end;
  end;
end.
