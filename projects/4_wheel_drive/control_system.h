 #include "global_vars.h"


void pid_calc() {
  pterm = kp * error;
  dterm = (kd * error);
  pid_term = -(pterm - dterm);
  if (apply_pid) locomotion(theta, strength, command, (int)pid_term);

  if (now - pid_sampling > 5) {
    pid_sampling = now;
  }
}
