#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include "Index.h"

#define ON_Board_LED 2
#define PulseSensorHRWire A0
#define LED_D1 D1

// WiFi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80);

// Timing variables
unsigned long previousMillisGetHR = 0;
unsigned long previousMillisHR = 0;

const long intervalGetHR = 10;      // Read sensor every 10 ms
const long intervalHR = 10000;      // Calculate BPM every 10 sec

// Heart Rate variables
int Threshold = 542;
int cntHB = 0;
bool ThresholdStat = true;
int BPMval = 0;

// ==========================
// Web Handlers
// ==========================

void handleRoot() {
  String s = MAIN_page;
  server.send(200, "text/html", s);
}

void handleHeartRate() {
  digitalWrite(ON_Board_LED, LOW);
  server.send(200, "text/plain", String(BPMval));
  digitalWrite(ON_Board_LED, HIGH);
}

// ==========================
// Heart Rate Reading
// ==========================

void GetHeartRate() {

  unsigned long currentMillisGetHR = millis();

  if (currentMillisGetHR - previousMillisGetHR >= intervalGetHR) {

    previousMillisGetHR = currentMillisGetHR;

    int PulseSensorHRVal = analogRead(PulseSensorHRWire);

    if (PulseSensorHRVal > Threshold && ThresholdStat == true) {
      cntHB++;
      ThresholdStat = false;
      digitalWrite(LED_D1, HIGH);
    }

    if (PulseSensorHRVal < Threshold) {
      ThresholdStat = true;
      digitalWrite(LED_D1, LOW);
    }
  }

  // Calculate BPM every 10 seconds
  unsigned long currentMillisHR = millis();

  if (currentMillisHR - previousMillisHR >= intervalHR) {
    previousMillisHR = currentMillisHR;

    BPMval = cntHB * 6;   // 10 sec × 6 = 60 sec

    Serial.print("BPM: ");
    Serial.println(BPMval);

    cntHB = 0;
  }
}

// ==========================
// Setup
// ==========================

void setup() {

  Serial.begin(115200);
  delay(500);

  pinMode(ON_Board_LED, OUTPUT);
  digitalWrite(ON_Board_LED, HIGH);

  pinMode(LED_D1, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println();
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    digitalWrite(ON_Board_LED, LOW);
    delay(250);
    digitalWrite(ON_Board_LED, HIGH);
    delay(250);
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/getHeartRate", handleHeartRate);
  server.begin();

  Serial.println("HTTP server started");
  Serial.println("Please wait 10 seconds to get the BPM value");
}

// ==========================
// Loop
// ==========================

void loop() {
  server.handleClient();
  GetHeartRate();
}