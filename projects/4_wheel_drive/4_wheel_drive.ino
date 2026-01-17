

// driving logic for 4 wheel mecanum drive


// Includes
#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <ArduinoJson.h>
#include <Wire.h>

#include "global_vars.h"
#include "MecanumDrive.h"
#include "uart_communication.h"
#include "setup_initialize.h"
#include "debug.h"
#include "control_system.h"

void setup() {
  Serial.begin(115200);
  
  mySerial.begin(9600);

  setup_init();
}

void loop() {
  now = millis();

  ReadBNO055();
  X
  Communication();

  Switch_Commands();

  pid_calc();

  prints();
}
  