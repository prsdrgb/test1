#include "global_vars.h"
#include <Arduino.h>


// setting up all the pins
void begin() {
  pinMode(FL_PWM_PIN, OUTPUT);
  pinMode(FR_PWM_PIN, OUTPUT);
  pinMode(RL_PWM_PIN, OUTPUT);
  pinMode(RR_PWM_PIN, OUTPUT);

  pinMode(FL_DIR_PIN, OUTPUT);
  pinMode(FR_DIR_PIN, OUTPUT);
  pinMode(RL_DIR_PIN, OUTPUT);
  pinMode(RR_DIR_PIN, OUTPUT);
}


void normalizationChecks() {
  FL_speed = constrain(FL_speed, -MAX_PWM, MAX_PWM);
  FR_speed = constrain(FR_speed, -MAX_PWM, MAX_PWM);
  RL_speed = constrain(RL_speed, -MAX_PWM, MAX_PWM);
  RR_speed = constrain(RR_speed, -MAX_PWM, MAX_PWM);
}


void applyMotorSpeed() {
  digitalWrite(FL_DIR_PIN, FL_speed <= 0);
  analogWrite(FL_PWM_PIN, abs((int)FL_speed));
  // Serial.print(FL_speed);
  // Serial.print("   ");

  digitalWrite(FR_DIR_PIN, FR_speed >= 0);
  analogWrite(FR_PWM_PIN, abs((int)FR_speed));
  // Serial.print(FR_speed);
  // Serial.print("   ");

  digitalWrite(RL_DIR_PIN, RL_speed >= 0);
  analogWrite(RL_PWM_PIN, abs((int)RL_speed));
  // Serial.print(RL_speed);
  // Serial.print("   ");

  digitalWrite(RR_DIR_PIN, RR_speed <= 0);
  analogWrite(RR_PWM_PIN, abs((int)RR_speed));
  // Serial.print(RR_speed);
  // Serial.println("   ");
}


// rotation vector setup for all the wheels
void locomotion(int theta, int strength, char command, int rot_strength) { 
  theta = 90+theta;
  angle = (theta) * (M_PI / 180.0);

  SP_FL = (1.7) * (strength) * sin(angle - (M_PI / 4)) - rot_strength;
  SP_FR = (1.4) * (strength) * cos(angle - (M_PI / 4)) + rot_strength;
  SP_RL = (1.6) * (strength) * cos(angle - (M_PI / 4)) - rot_strength;
  SP_RR = (1.8) * (strength) * sin(angle - (M_PI / 4)) + rot_strength;

  speed_error_FL = SP_FL - FL_speed;
  speed_error_FR = SP_FR - FR_speed;
  speed_error_RL = SP_RL - RL_speed;
  speed_error_RR = SP_RR - RR_speed;

  if (abs(speed_error_FL) > 10) FL_speed += speed_error_FL/abs(speed_error_FL) * 1;
  else FL_speed = SP_FL;
  
  if (abs(speed_error_FR) > 10) FR_speed += speed_error_FR/abs(speed_error_FR) * 1;
  else FR_speed = SP_FR;
  
  if (abs(speed_error_RL) > 10) RL_speed += speed_error_RL/abs(speed_error_RL) * 1;
  else RL_speed = SP_RL;
  
  if (abs(speed_error_RR) > 10) RR_speed += speed_error_RR/abs(speed_error_RR) * 1;
  else RR_speed = SP_RR;
  
  

  normalizationChecks();
  applyMotorSpeed();
}


// stop all motors
void stopMotors() {
  FL_speed = 0;
  FR_speed = 0;
  RL_speed = 0;
  RR_speed = 0;
  applyMotorSpeed();
}


void ReadBNO055() {

  sensors_event_t event;

  if (now - bno_last_time > 20) {

    bno.getEvent(&event, Adafruit_BNO055::VECTOR_EULER);
    bno.getEvent(&event);

    yaw_angle = event.orientation.x;

    if (yaw_angle > 180) yaw_angle -= 360;

    Serial.print(yaw_angle);
    Serial.print("   ");
    
    bno_last_time = now;
  }
}

