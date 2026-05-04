#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>

const char* ssid = "ACT102633357678";
const char* password = "24281311";

WiFiServer server(80);

// RX = D6, TX = D5
SoftwareSerial arduinoSerial(D6, D5);

void setup() {
  Serial.begin(9600);
  arduinoSerial.begin(9600);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println("Connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {

  WiFiClient client = server.available();
  if (!client) return;

  while (!client.available()) delay(1);

  String req = client.readStringUntil('\r');

  // SEND COMMANDS
  if (req.indexOf("/on") != -1) {
    arduinoSerial.println("ON");
  }
  else if (req.indexOf("/off") != -1) {
    arduinoSerial.println("OFF");
  }
  else if (req.indexOf("/auto") != -1) {
    arduinoSerial.println("AUTO");
  }

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/plain");
  client.println();
  client.println("OK");

  client.stop();
}