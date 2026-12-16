begin
 Считать уровень PIR-датчика PF2 (pir_now);
 PirState := pir_now;
 if Передний фронт PIR (pir_now = 1 и PirPrev = 0) then
  begin
   if SystemEnabled = 1 и нет останова и привод активен then
    begin
     ObjectStopActive := 1;
     StopTimerMs := StopTimeMs;
    end;
  end;
 PirPrev := pir_now;
 if ObjectStopActive = 1 then
  begin
   if StopTimerMs > 0 then
    StopTimerMs := StopTimerMs - 1;
   if StopTimerMs = 0 then
    ObjectStopActive := 0;
  end;
end.
