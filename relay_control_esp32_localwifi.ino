/*
  ESP32 Relay Control via Web Browser

  ----------- WIRING ------------

  ESP32        Relay Module
  ------       --------------
  GPIO 5  ---> IN   (control signal)
  GND     ---> GND  (MUST be common)
  5V/VIN  ---> VCC  (relay power)

  ⚠️ IMPORTANT:
  - Relay is ACTIVE LOW:
      LOW  → ON
      HIGH → OFF

  - Use safe GPIO pins:
      GOOD: 5, 18, 19, 21, 22, 23
      AVOID: 0, 2, 12, 15 (boot pins)

  - If using external 5V supply:
      CONNECT GND of supply to ESP32 GND

  ----------- USAGE ------------

  Open browser:
      http://<ESP32_IP>

  Then click ON / OFF buttons

*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

// Your WiFi credentials
const char* ssid = "cromastone";
const char* password = "k12345678";

// Create web server on port 80
WebServer server(80);

// Relay pin (change if needed)
int relayPin = 5;  // GPIO5 (safe pin)

// -------------------- WEB PAGE --------------------
void handleRoot() {
  Serial.println("Root page requested");

  String page = "<html><body>";
  page += "<h1>ESP32 Relay Control</h1>";
  page += "<a href=\"/on\"><button style='font-size:20px'>ON</button></a> ";
  page += "<a href=\"/off\"><button style='font-size:20px'>OFF</button></a>";
  page += "</body></html>";

  server.send(200, "text/html", page);
}

// -------------------- RELAY CONTROL --------------------
void relayOn() {
  Serial.println("Relay ON requested");
  digitalWrite(relayPin, LOW);   // ACTIVE LOW → ON
  server.send(200, "text/html", "Relay ON<br><a href='/'>Back</a>");
}

void relayOff() {
  Serial.println("Relay OFF requested");
  digitalWrite(relayPin, HIGH);  // OFF
  server.send(200, "text/html", "Relay OFF<br><a href='/'>Back</a>");
}

// -------------------- SETUP --------------------
void setup() {

  // Set relay OFF immediately at boot
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);

  Serial.begin(9600);
  delay(100);

  Serial.println("\nConnecting to WiFi...");

  WiFi.begin(ssid, password);

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // mDNS (optional)
  if (MDNS.begin("esp32")) {
    Serial.println("mDNS started → http://esp32.local");
  }

  // Define routes
  server.on("/", handleRoot);
  server.on("/on", relayOn);
  server.on("/off", relayOff);

  server.begin();
  Serial.println("HTTP server started");
}

// -------------------- LOOP --------------------
void loop() {
  server.handleClient();
}