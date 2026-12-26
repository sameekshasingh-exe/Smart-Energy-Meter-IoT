
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <HTTPClient.h>

#define SUPPLY_PIN 34
#define LOAD_PIN 35

// WiFi credentials
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ThingSpeak credentials
const char* API_KEY = "API KEY";

LiquidCrystal_I2C lcd(0x27, 16, 2);

const float VOLTAGE = 12.0;
const float THEFT_THRESHOLD = 0.5;

float energyWh = 0;

unsigned long previousMillis = 0;
unsigned long displayMillis = 0;
unsigned long uploadMillis = 0;

bool showEnergy = false;

// Send readings to ThingSpeak
void sendToCloud(float supply, float load,
                 float power, float energy,
                 float difference, int alert) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  String url = "http://api.thingspeak.com/update?api_key=";
  url += API_KEY;

  url += "&field1=" + String(supply, 2);
  url += "&field2=" + String(load, 2);
  url += "&field3=" + String(power, 2);
  url += "&field4=" + String(energy, 4);
  url += "&field5=" + String(difference, 2);
  url += "&field6=" + String(alert);

  if (http.begin(client, url)) {

    int code = http.GET();

    if (code > 0) {

      String response = http.getString();

      Serial.print("ThingSpeak response: ");
      Serial.println(response);

      if (response.toInt() > 0) {
        Serial.println("Upload successful!");
      } else {
        Serial.println("Upload rejected. Check API key/rate limit.");
      }

    } else {
      Serial.println("HTTP connection failed");
    }

    http.end();
  }
}

// Setup
void setup() {

  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  lcd.print("Smart Energy");
  lcd.setCursor(0, 1);
  lcd.print("Connecting WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  lcd.clear();
  lcd.print("WiFi Connected");

  delay(1500);

  previousMillis = millis();
}

// Main program
void loop() {

  unsigned long now = millis();

  // Calculate elapsed time
  float elapsedHours =
    (now - previousMillis) / 3600000.0;

  previousMillis = now;

  // Read potentiometers
  int supplyRaw = analogRead(SUPPLY_PIN);
  int loadRaw = analogRead(LOAD_PIN);

  // Convert readings into simulated current
  float supply = supplyRaw * 5.0 / 4095.0;
  float load = loadRaw * 5.0 / 4095.0;

  // Calculate current difference
  float difference = supply - load;

  if (difference < 0) {
    difference = -difference;
  }

  // Calculate power
  float power = VOLTAGE * load;

  // Calculate energy
  energyWh += power * elapsedHours;

  // Theft alert: 1 = Alert, 0 = Normal
  int alert = (difference > THEFT_THRESHOLD) ? 1 : 0;

  // LCD display
  if (now - displayMillis >= 2000) {

    displayMillis = now;
    showEnergy = !showEnergy;

    lcd.clear();

    if (showEnergy) {

      lcd.setCursor(0, 0);
      lcd.print("E:");
      lcd.print(energyWh, 3);
      lcd.print(" Wh");

      lcd.setCursor(0, 1);
      lcd.print(energyWh / 1000.0, 6);
      lcd.print(" kWh");

    } else {

      lcd.setCursor(0, 0);
      lcd.print("S:");
      lcd.print(supply, 2);
      lcd.print(" L:");
      lcd.print(load, 2);

      lcd.setCursor(0, 1);

      if (alert == 1) {
        lcd.print("ALERT D:");
        lcd.print(difference, 2);
      } else {
        lcd.print("STATUS: Normal");
      }
    }
  }

  // Upload readings every 20 seconds
  if (now - uploadMillis >= 20000) {

    uploadMillis = now;

    sendToCloud(supply, load, power,
                energyWh, difference, alert);
  }

  // Serial Monitor output
  Serial.print("Supply: ");
  Serial.println(supply);

  Serial.print("Load: ");
  Serial.println(load);

  Serial.print("Power: ");
  Serial.println(power);

  Serial.print("Energy: ");
  Serial.println(energyWh);

  Serial.print("Difference: ");
  Serial.println(difference);

  Serial.print("Theft Alert: ");
  Serial.println(alert);

  Serial.println("---------------------");

  delay(100);
}
