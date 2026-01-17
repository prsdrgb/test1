#include "global_vars.h"


void pid_calc() {
  if (now - pid_sampling > 5) {
    
    pterm = kp * error;
    dterm = (kd * error);
    pid_term = -(pterm - dterm);
    if (apply_pid) locomotion(theta, strength, command, (int)pid_term);

    pid_sampling = now;
  }
}

void wait(int delay) {
  unsigned long curr = millis();
  while (millis() - curr <= delay) {

    ReadBNO055();
    Communication();
    pid_calc();
    prints();
  }
}