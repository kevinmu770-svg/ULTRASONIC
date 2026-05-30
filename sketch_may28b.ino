#include <ArduinoJson.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>

const char* ssid = "kelcy";
const char* pass = "12345678";

const char* servername = "http://192.168.0.101/kevin/insert.php";

#define trigpin D2
#define echopin D4
#define redled D5
#define greenled D6
#define buzzerpin D7

float distance;
long duration;

void setup() {

  Serial.begin(115200);

  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);
  pinMode(redled, OUTPUT);
  pinMode(greenled, OUTPUT);
  pinMode(buzzerpin, OUTPUT);

  WiFi.begin(ssid, pass);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigpin, LOW);

  duration = pulseIn(echopin, HIGH);

  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < 20) {

    digitalWrite(redled, HIGH);
    digitalWrite(buzzerpin, HIGH);
    digitalWrite(greenled, LOW);

  }
  else if (distance >= 20 && distance < 200) {

    digitalWrite(redled, LOW);
    digitalWrite(buzzerpin, LOW);
    digitalWrite(greenled, HIGH);

  }
  else {

    digitalWrite(redled, LOW);
    digitalWrite(buzzerpin, LOW);
    digitalWrite(greenled, LOW);
  }

  if (WiFi.status() == WL_CONNECTED) {

    WiFiClient client;
    HTTPClient http;

    http.begin(client, servername);

    http.addHeader("Content-Type", "application/json");

    StaticJsonDocument<200> doc;

    doc["distance"] = distance;

    String jsonData;

    serializeJson(doc, jsonData);

    Serial.println(jsonData);

    int response = http.POST(jsonData);

    Serial.print("HTTP Response: ");
    Serial.println(response);

    String responseBody = http.getString();

    Serial.println(responseBody);

    http.end();
  }

  delay(2000);
}