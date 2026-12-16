begin
 Сбросить RCC_CFGR, выключить PLL и HSE;
 while Флаги SWS, PLLRDY, HSERDY не сброшены do
  Ожидание останова генераторов;
 Включить внешний кварц HSE 8 МГц (HSEON = 1);
 while Флаг готовности HSERDY = 0 do
  Ожидание стабилизации HSE;
 Включить контроль тактирования CSSON;
 Настроить PLL от HSE (PLLM=4, PLLN=180, PLLP=2, PLLQ=8);
 Включить PLL (PLLON = 1);
 while Флаг готовности PLLRDY = 0 do
  Ожидание захвата частоты PLL (180 МГц);
 Установить задержку Flash = 5 циклов (5WS);
 Задать делители AHB /1, APB1 /4, APB2 /2, MCO2 /5;
 Переключить источник SYSCLK на PLL (SW = PLL);
 while Источник SWS <> PLL do
  Ожидание переключения системной шины;
end.
