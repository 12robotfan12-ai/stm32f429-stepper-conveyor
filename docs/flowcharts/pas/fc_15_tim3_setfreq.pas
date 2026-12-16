begin
 if freq_hz < 20 Гц then
  freq_hz := 20;
 period_us := 1000000 / freq_hz;
 if period_us > 65535 мкс then
  period_us := 65535;
 Записать TIM3_ARR := period_us - 1;
end.
