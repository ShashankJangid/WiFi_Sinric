#include <SinricPro.h>
#include <SinricProSwitch.h>
#include <ESP8266WiFi.h>

// Replace with your network credentials
const char* ssid = "Airtel_pawa_5696";
const char* password = "air95821";

// Replace with your Sinric Pro credentials
const char* APP_KEY = "c5ab7c4f-1b74-445c-88f6-0b7c3a4d6791";
const char* APP_SECRET = "ec79934f-326b-4d8f-a462-b6d8ac6d37da-d4c7044f-c24a-406c-b8c2-c9b6b871dcfd";
const char* SWITCH_ID = "67e646ccbddfc53e33c1284a";

#define RELAY_PIN D1 // Pin connected to the relay

/**
 * Callback function for Sinric Pro.
 * This function is called when the switch state changes.
 */
bool onPowerState(const String &deviceId, bool &state) {
  if (deviceId == SWITCH_ID) { // Check if the correct device triggered the event
    if (state) { // If the state is ON
      digitalWrite(RELAY_PIN, LOW); // Turn the relay ON (active LOW)
      Serial.println("Relay ON: Lock activated");
      delay(1500); // Keep the lock ON for 1 second
      digitalWrite(RELAY_PIN, HIGH); // Turn the relay OFF
      Serial.println("Relay OFF: Lock deactivated");
    } else { // If the state is OFF
      digitalWrite(RELAY_PIN, HIGH); // Ensure the relay stays OFF
      Serial.println("Relay OFF (from app)");
    }
  }
  return true; // Report success to Sinric Pro
}

/**
 * Setup WiFi connection.
 */
void setupWiFi() {
  Serial.printf("Connecting to WiFi: %s", ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println(" Connected!");
}

void setup() {
  // Initialize serial communication
  Serial.begin(115200);

  // Initialize relay pin as output and set it to HIGH (OFF)
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Ensure relay starts in OFF state

  // Connect to WiFi
  setupWiFi();

  // Initialize Sinric Pro
  SinricProSwitch& mySwitch = SinricPro[SWITCH_ID];
  mySwitch.onPowerState(onPowerState); // Attach callback function

  // Start Sinric Pro
  SinricPro.begin(APP_KEY, APP_SECRET);
}

void loop() {
  SinricPro.handle(); // Handle Sinric Pro events
}