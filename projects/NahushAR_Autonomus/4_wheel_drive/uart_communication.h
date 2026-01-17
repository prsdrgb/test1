#include "HardwareSerial.h"
#include "global_vars.h"
#include "Arduino.h"
// comminication and commands

void Communication() {
  //--------serial, json string parser logic
  if (Serial.available()) {

    String message = Serial.readStringUntil('\n');
    String control_data;

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, message);
    Serial.print(message + "   ");
    if (err) {
      Serial.print("JSON ERR: ");
      Serial.println(err.c_str());
      return;
    }

    control_data = doc["LOC"].as<String>();
    // Serial.print(control_data + "   ");

    //-------------command string to Instruc_vector parser logic
    command = control_data.charAt(0);
    rot_strength = control_data.substring(1, 4).toInt();
    theta = control_data.substring(4, 7).toInt();
    // theta = 180-theta;
    // strength = control_data.substring(7, 10).toInt();
    strength = 40;   
  }
}


void Switch_Commands() {

  now = millis();
  dt = now - last_time;

  if (dt > 10) {
    // Mecanum Drive Logic
    Serial.print("entered smapling for commands   ");
    error = set_angle - yaw_angle;

    switch (command) {
      case 'S':
        locomotion(theta, strength, command, 0);
        // digitalWrite(F_pin_L, LOW);
        // digitalWrite(R_pin_L, LOW);
        // digitalWrite(R_pin_H, LOW);
        // digitalWrite(F_pin_H, LOW);

        // digitalWrite(grippin, LOW);
        // digitalWrite(ungrippin, LOW);
        // digitalWrite(extendpin, LOW);
        // digitalWrite(retractpin, LOW);

        apply_pid = true;
        break;


      case 'L':
        locomotion(theta, strength, command, rot_strength);
        apply_pid = false;
        set_angle = yaw_angle;
        break;


      case 'R':
        locomotion(theta, strength, command, -rot_strength);
        apply_pid = false;
        set_angle = yaw_angle;
        break;






      case 'O':
        digitalWrite(F_pin_L, HIGH);
        wait(300);
        digitalWrite(F_pin_L, 0);
        break;


      case 'd':
        digitalWrite(F_pin_H, HIGH);
        wait(500);
        digitalWrite(F_pin_H, LOW);
        break;


      case 'E':
        digitalWrite(R_pin_L, HIGH);
        wait(500);
        digitalWrite(R_pin_L, LOW);
        break;


      case 'g':
        digitalWrite(R_pin_H, HIGH);
        wait(500);
        digitalWrite(R_pin_H, LOW);
        break;


      case 'o':
        digitalWrite(F_pin_H, HIGH);
        digitalWrite(R_pin_H, HIGH);
        wait(600);
        digitalWrite(F_pin_H, LOW);
        digitalWrite(R_pin_H, LOW);
        break;


      case 'e':
        digitalWrite(F_pin_L, HIGH);
        digitalWrite(R_pin_L, HIGH);
        wait(600);
        digitalWrite(F_pin_L, LOW);
        digitalWrite(R_pin_L, LOW);
        break;

      default:
        Serial.println("none");
        apply_pid = false;
        break;
    }
    last_time = now;
  }
}
