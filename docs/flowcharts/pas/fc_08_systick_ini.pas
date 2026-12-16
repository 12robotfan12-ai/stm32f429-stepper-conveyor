begin
 Отключить таймер SysTick (ENABLE = 0);
 Разрешить прерывание TICKINT и выбрать источник SYSCLK;
 Загрузить SysTick_LOAD := 179999 (период 1 мс при 180 МГц);
 Сбросить текущий счётчик SysTick_VAL := 0;
 Запустить системный таймер SysTick (ENABLE = 1);
end.
