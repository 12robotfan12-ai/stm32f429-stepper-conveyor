begin
 if SystemEnabled = 0 then
  begin
   Погасить все светодиоды LD1, LD2, LD3;
  end
 else
  begin
   if MotorRunning = 1 then
    begin
     if WorkMode = 0 then
      Включить LD1 (зелёный, горит)
     else
      Мигать LD1 с частотой 2 Гц (период 500 мс);
    end
   else
    Погасить LD1;
   if SettingsMode = 0 then
    Погасить LD2
   else
    if SettingsParam = 1 then
     Включить LD2 (горит постоянно)
    else
     if SettingsParam = 2 then
      Мигать LD2 с частотой 1 Гц
     else
      Мигать LD2 с частотой 4 Гц;
   Установить LD3 (красный) по флагу ObjectStopActive;
  end;
end.
