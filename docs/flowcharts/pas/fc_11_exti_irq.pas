begin
 Сбросить флаг прерывания EXTI_PR для линии (PR0 или PR1);
 if Кнопка не отслеживается и Cooldown = 0 then
  begin
   BtnTracking := 1;
   BtnLongDone := 0;
   BtnHoldTime := 0;
   BtnReleaseCount := 0;
  end;
end.
