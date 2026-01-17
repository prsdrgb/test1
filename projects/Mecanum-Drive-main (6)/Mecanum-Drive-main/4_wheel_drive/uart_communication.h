// comminication and commands
#include "spear_head.h"
#include "Arduino.h"
#include "global_vars.h"

void Communication() {
  //--------serial, json string parser logic
  if (mySerial.available()) {

    String message = mySerial.readStringUntil('\n');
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
    strength = control_data.substring(7, 10).toInt();
  }
}

void Switch_Commands() {
  dt = now - last_time;
  if (dt > 10) {
    // Mecanum Drive Logic
    Serial.print("entered smapling for commands   ");
    error = set_angle - yaw_angle;

    switch (command) {
      case 'S':
        locomotion(theta, strength, command, 0);
        digitalWrite(F_pin_L, LOW);
        digitalWrite(R_pin_L, LOW);
        digitalWrite(R_pin_H, LOW);
        digitalWrite(F_pin_H, LOW);
        digitalWrite(RetractPin, LOW);
        digitalWrite(ExtendPin, LOW);
        digitalWrite(ReleasePin, LOW);
        digitalWrite(GripPin, LOW);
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
        break;


      case 'd':
        digitalWrite(F_pin_H, HIGH);
        break;


      case 'E':
        digitalWrite(R_pin_L, HIGH);
        break;


      case 'g':
        digitalWrite(R_pin_H, HIGH);
        break;

      case 'o':
        digitalWrite(F_pin_H, HIGH);
        digitalWrite(R_pin_H, HIGH);
        break;


      case 'e':
        digitalWrite(F_pin_L, HIGH);
        digitalWrite(R_pin_L, HIGH);
        break;

      case 'A':
        grip();
        break;

      case 'B':
        ungrip();
        break;

      case 'X':
        retract();
        break;

      case 'Y':
        extend();
        break;  

      default:
        Serial.println("none");
        apply_pid = false;
        break;
    }
    last_time = now;
  }
}
