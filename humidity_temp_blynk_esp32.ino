#define BLYNK_PRINT Serial

// #define BLYNK_TEMPLATE_ID "TMPLxxxx"
// #define BLYNK_TEMPLATE_NAME "esphumid"
// #define BLYNK_AUTH_TOKEN "YourAuthToken"



#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "firestone";
char pass[] = "swormfire";

#define DHTPIN 18
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

void sendDHT() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT read failed");
    return;
  }

  Serial.printf("Temp: %.1f C | Humidity: %.1f %%\n", t, h);

  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, h);
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(3000L, sendDHT); // every 3 sec
}

void loop() {
  Blynk.run();
  timer.run();
}
