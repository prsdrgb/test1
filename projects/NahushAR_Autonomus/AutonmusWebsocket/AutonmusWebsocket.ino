#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

const char* ssid     = "Doraemon";
const char* password = "12412130";

String message;

WebSocketsServer webSocket(81);

void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length)
{
  switch (type)
  {
    case WStype_CONNECTED:
    
    Serial.println("🟢 Unity Connected");
    break;

    case WStype_DISCONNECTED:
    Serial.println("🔴 Unity Disconnected");
    break;

    case WStype_TEXT:
    {
        // Serial.print("RAW → ");
        Serial.println((char*)payload);

        StaticJsonDocument<128> doc;
        DeserializationError err = deserializeJson(doc, payload);

        if (err)
        {
            Serial.print("❌ JSON Error: ");
            Serial.println(err.c_str());
            return;
        }

        // ================= GET LOC =================
        const char* loc = doc["LOC"];

        if (!loc)
        {
            Serial.println("❌ LOC field missing");
            return;
        }

        // Expected format: Sωωωθθθvvv (10 chars)
        if (strlen(loc) != 10 || loc[0] != 'S')
        {
            Serial.println("❌ Invalid LOC format");
            return;
        }

        message = (char*)payload;

        // // ================= PARSE =================
        // int omega =
        //     (loc[1] - '0') * 100 +
        //     (loc[2] - '0') * 10 +
        //     (loc[3] - '0');

        // int theta =
        //     (loc[4] - '0') * 100 +
        //     (loc[5] - '0') * 10 +
        //     (loc[6] - '0');

        // int velocity =
        //     (loc[7] - '0') * 100 +
        //     (loc[8] - '0') * 10 +
        //     (loc[9] - '0');

        // // ================= DEBUG =================
        // Serial.print("ω (omega): ");
        // Serial.println(omega);

        // Serial.print("θ (theta): ");
        // Serial.println(theta);

        // Serial.print("v (velocity): ");
        // Serial.println(velocity);

        // ================= CONTROL =================
        // TODO:
        // driveMotors(omega, theta, velocity);
    }
    break;
  }
}

void setup()
{
  Serial.begin(115200);
  delay(1000);
  Serial1.begin(9600, SERIAL_8N1, 18, 19);

  WiFi.softAP(ssid, password);
  Serial.print("📡 AP IP: ");
  Serial.println(WiFi.softAPIP());

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);

  Serial.println("🚀 WebSocket server started");
}

void loop()
{
  webSocket.loop();
  Serial1.println(message);
}