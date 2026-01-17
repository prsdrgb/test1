#if !defined(ESP32)
#error This code is intended to run only on the ESP32 boards ! Please check your Tools->Board setting.
#endif


#include <WiFiClientSecure.h>
#include <WebSocketsServer_Generic.h>
#include <Arduino.h>
#include "ArduinoJson.h"
#include <WiFi.h>
#include <Wire.h>
#include "globals.h"


WebSocketsServer webSocket = WebSocketsServer(WS_PORT);
String controllerdata = "\{\"LOC\"\:\"S000400000\"\}";
String StaticStr;


JsonDocument json;  //Allocates a dynamic JSON document with 200 bytes of capacity. never used in this code.


void webSocketEvent(const uint8_t& num, const WStype_t& type, uint8_t* payload, const size_t& length) {

  switch (type) {

    case WStype_DISCONNECTED:
      {
        Serial.printf("[%u] Disconnected!\n", num);
        digitalWrite(LED, LOW);
        delay(10);
        controllerdata = "\{\"LOC\"\:\"S000400000\"\}";  //json string that is initialized to: {"LOC":"S000400000"}
        Serial1.print(controllerdata);
        Serial1.println("*");
        break;
      }

    case WStype_CONNECTED:
      {
        Serial.print("");
        IPAddress ip = webSocket.remoteIP(num);
        Serial.printf("[%u] Connected from %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
        digitalWrite(LED, HIGH);
        delay(10);
        break;
      }

    case WStype_TEXT:  //-----------------------------------THIS IS THE CASE WHERE PRINTING  HAPPENS.
      {
        controllerdata = (char*)payload;

        Serial.write(payload, length);
        Serial.println("*");

        break;
      }

    case WStype_ERROR:
      Serial.println("error occured");
      break;
    default:
      break;
  }
}



void setup() {
  Serial.begin(38400);
  Serial1.begin(9600, SERIAL_8N1, 18, 19);  // <---------(!)--note this baud rate of the output serial  // Serial2.begin(38400);

  Wire.begin(21, 22);

  long currentt = millis();
  delay(100);
  pinMode(LED, OUTPUT);
  WiFi.mode(WIFI_MODE_APSTA);
  WiFi.begin("R2_testing", "123456789");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(800);
  }


  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.print("WebSocket Server started @ IP address: ");
  Serial.println(WiFi.localIP());
  delay(800);
}



void loop() {
  webSocket.loop();
  Serial1.print(controllerdata);
  Serial1.println("*");
}