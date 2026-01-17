#pragma once
#include <Arduino.h>


Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire);
HardwareSerial &mySerial = Serial3;

#define WEBSOCKETS_LOGLEVEL 2
#define LED 2
#define wifi 4
#define WS_PORT 80


// MecanumDrive pinouts :-
const int RL_PWM_PIN = 10;
const int RR_PWM_PIN = 9;
const int FR_PWM_PIN = 12;
const int FL_PWM_PIN = 11;
const int RL_DIR_PIN = 32;
const int RR_DIR_PIN = 30;
const int FR_DIR_PIN = 36;
const int FL_DIR_PIN = 34;

// Pistons Vars
const int F_pin_L = 27;
const int F_pin_H = 29;
const int R_pin_L = 33;
const int R_pin_H = 31;


// websocket intakes
String message = "";
String control_data = "S000400000";
char command = 'S';
int rot_strength = 0;
int theta = 0;
int strength = 0;
double angle;


long long int now, last_time = 0, bno_last_time = 0;
uint8_t dt, Sampling_timer_1;


// PID
float kp = 3, pterm = 0;
float ki = 0.08, iterm = 0;
float kd = 0.6, dterm = 0;
float yaw_angle = 1000000;
bool apply_pid = false;
float set_angle, error;
unsigned long pid_sampling;
float pid_term;



// Mecanum Drive
int MAX_PWM = 100;
int MAX_STRENGTH = 100;
int MAX_ROT_STRENGTH = 100;
float FL_speed, FR_speed, RL_speed, RR_speed;

int SP_FL, speed_error_FL;
int SP_FR, speed_error_FR;
int SP_RL, speed_error_RL;
int SP_RR, speed_error_RR;

Servo Servo1;
int grippin = 23;
int ungrippin = 35;
int extendpin = 37;
int retractpin = 39;
int servopin = 7;

void wait(int);
