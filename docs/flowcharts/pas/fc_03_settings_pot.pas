begin
 Сбросить флаг AdcTickFlag;
 AdcRaw := ADC1_ReadAvg(канал 3);
 if Режим настройки активен (SettingsMode = 1) then
  begin
   if Защёлка не снята (PotUnlocked = 0) then
    begin
     if |AdcRaw - AdcAnchor| > 80 then
      PotUnlocked := 1;
    end;
   if Защёлка снята (PotUnlocked = 1) then
    begin
     if SettingsParam = 1 (Скорость) then
      begin
       SpeedPercent := 10 + AdcRaw * 90 / 4095;
       StepFreqHz := SpeedPercent * 5;
       TIM3_SetStepFreq(StepFreqHz);
      end
     else
      if SettingsParam = 2 (Длина) then
       TargetSteps := 200 + AdcRaw * 3896 / 4095
      else
       StopTimeMs := 500 + AdcRaw * 4500 / 4095;
    end;
  end;
end.
