#include "global_vars.h"
#include "Arduino.h"
void setup_init() {
  begin();
  locomotion(0, 0, 'S', 0);
  now = millis();
  dt = 1;

  pinMode(F_pin_L, OUTPUT);
  pinMode(F_pin_H, OUTPUT);
  pinMode(R_pin_L, OUTPUT);
  pinMode(R_pin_H, OUTPUT);

  pinMode(grippin, OUTPUT);
  pinMode(ungrippin, OUTPUT);
  pinMode(extendpin, OUTPUT);
  pinMode(retractpin, OUTPUT);

  digitalWrite(F_pin_L, LOW);
  digitalWrite(R_pin_L, LOW);
  digitalWrite(R_pin_H, HIGH);
  digitalWrite(F_pin_H, HIGH);

  digitalWrite(ungrippin, HIGH);
  digitalWrite(retractpin, HIGH);
  digitalWrite(extendpin, LOW);
  digitalWrite(grippin, LOW);

  Servo1.attach(servopin);

  Servo1.write(140);

  delay(2000);

  digitalWrite(R_pin_H, LOW);
  digitalWrite(F_pin_H, LOW);

  digitalWrite(ungrippin, LOW);
  digitalWrite(retractpin, LOW);

  if (!bno.begin()) {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
  }
  Serial.print(F("BNO status: "));
  Serial.print("wait for BNO to callibirate");
  
  delay(2000);
  Serial.println("BNO done setting up!");
}
