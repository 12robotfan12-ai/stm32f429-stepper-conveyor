begin
 phase := phase и 7;
 bsrr := 0;
 Сформировать биты BS7/BR7 по StepSeq[phase][0] (IN1 PD7);
 Сформировать биты BS6/BR6 по StepSeq[phase][1] (IN2 PD6);
 Сформировать биты BS5/BR5 по StepSeq[phase][2] (IN3 PD5);
 Сформировать биты BS4/BR4 по StepSeq[phase][3] (IN4 PD4);
 Атомарно записать bsrr в регистр GPIOD_BSRR;
end.
