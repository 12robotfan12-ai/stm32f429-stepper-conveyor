begin
 sum := 0;
 for i := 0 to 7 do
  begin
   if Флаг переполнения ADC1_SR_OVR = 1 then
    Сбросить флаг ADC1_SR_OVR;
   Записать номер канала в ADC1_SQR3_SQ1;
   Запустить преобразование ADC1_CR2_SWSTART;
   while Флаг готовности ADC1_SR_EOC = 0 do
    Ожидание завершения преобразования;
   sum := sum + чтение ADC1_DR;
  end;
 Вернуть усреднённое значение (sum >> 3);
end.
