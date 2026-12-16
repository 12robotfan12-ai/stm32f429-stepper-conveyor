begin
 SysTickMs := SysTickMs + 1;
 AdcCounter := AdcCounter + 1;
 if AdcCounter >= 20 мс then
  begin
   AdcCounter := 0;
   AdcTickFlag := 1;
  end;
 if Кнопка SB1/SB2 отслеживается (Tracking = 1) then
  begin
   if Уровень на пине PF0/PF1 = 1 then
    begin
     ReleaseCount := 0, HoldTime := HoldTime + 1;
     if HoldTime >= 1000 мс и LongDone = 0 then
      begin
       LongDone := 1;
       BtnEvent := 2 (длинное нажатие);
      end;
    end
   else
    begin
     ReleaseCount := ReleaseCount + 1;
     if ReleaseCount >= 30 мс then
      begin
       Tracking := 0, Cooldown := 50 мс;
       if LongDone = 0 и HoldTime >= 30 мс then
        BtnEvent := 1 (короткое нажатие);
      end;
    end;
  end;
 Считать уровень кнопки SB3 (PF3) с антидребезгом 30 мс;
 if Зафиксирован фронт нажатия SB3 (0 -> 1) then
  BtnPowerEvent := 1;
end.
