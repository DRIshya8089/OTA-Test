#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

#define ELEGANTOTA_USE_ASYNC_WEBSERVER 1
#include <ElegantOTA.h> 

const char *ssid = "SIVAN";
const char *password = "anilkrishnan0638";
#define LED_PIN 2 

// --- STATIC IP CONFIGURATION ---
// You can change "100" to any number between 2 and 254 not in use by other devices
IPAddress local_IP(192, 168, 1, 100); 
IPAddress gateway(192, 168, 1, 1);    
IPAddress subnet(255, 255, 255, 0);   
IPAddress primaryDNS(8, 8, 8, 8);   // Optional
IPAddress secondaryDNS(8, 8, 4, 4); // Optional

AsyncWebServer server(80);

// Variables for non-blocking blink
unsigned long previousMillis = 0;
const long interval = 100; 
bool ledState = LOW;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  
  // Apply Static IP settings
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("STA Failed to configure Static IP");
  }

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nConnected!");
  Serial.print("Fixed IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", "OTA Ready. Fixed IP: " + WiFi.localIP().toString());
  });

  ElegantOTA.begin(&server);    
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Non-blocking Blink Pattern
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}