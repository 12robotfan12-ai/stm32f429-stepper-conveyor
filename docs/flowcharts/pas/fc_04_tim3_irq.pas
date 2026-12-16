begin
 if Флаг переполнения TIM3 UIF = 1 then
  begin
   Сбросить флаг TIM3_SR_UIF;
   if Двигатель разрешён (MotorRunning = 1) then
    begin
     if Позиционный режим (WorkMode = 1) then
      begin
       if StepsRemaining > 0 then
        begin
         StepPhase := (StepPhase + 1) и 7;
         Stepper_ApplyPhase(StepPhase);
         StepCount := StepCount + 1;
         StepsRemaining := StepsRemaining - 1;
         if StepsRemaining = 0 then
          begin
           PosRunning := 0, MotorRunning := 0;
           Stepper_Off;
          end;
        end
       else
        begin
         PosRunning := 0, MotorRunning := 0;
         Stepper_Off;
        end;
      end
     else
      begin
       StepPhase := (StepPhase + 1) и 7;
       Stepper_ApplyPhase(StepPhase);
       StepCount := StepCount + 1;
      end;
    end
   else
    Stepper_Off;
  end;
end.
