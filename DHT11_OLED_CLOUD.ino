#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"
#include <ESP8266WiFi.h>
#include "ThingSpeak.h"

#define DHTPIN D4       // D4 on NodeMCU
#define DHTTYPE DHT11   // Using DHT11 sensor

DHT dht(DHTPIN, DHTTYPE);

// OLED display size
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const char* ssid = "Tenda_lab";
const char* password = "Bias@2025";

// ThingSpeak credentials
unsigned long channelID = 3114678;
const char* writeAPIKey = "R1YYAC7B64IAQYOL";
WiFiClient client;

void setup() {
  Serial.begin(9600);
  Serial.println("DHT11 Sensor Test");

  dht.begin();  // Initialize the sensor

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");

  display.clearDisplay();
  display.setCursor(0,0);
  display.println("WiFi Connected!");
  display.display();
  delay(2000);

  ThingSpeak.begin(client);
}

void loop() {
  // Read humidity and temperature
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();     // Celsius

  // Check if reading failed
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  // Print values to Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C ");

  // Print to OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(F("DHT11 Sensor"));

  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print("H: ");
  display.print(humidity, 1);
  display.println(" %");

  display.setCursor(0, 45);
  display.print("T: ");
  display.print(temperature, 1);
  display.println(" C");

  display.display(); // Update screen

  // Send to ThingSpeak
  ThingSpeak.setField(1, temperature);
  ThingSpeak.setField(2, humidity);

  int response = ThingSpeak.writeFields(channelID, writeAPIKey);

  if (response == 200) {
    Serial.println("Data sent successfully!");
  } else {
    Serial.print("Error sending data. HTTP error code: ");
    Serial.println(response);
  }

  // Wait 20 seconds (ThingSpeak minimum is 15 seconds)
  delay(20000);  // Changed from 2000 to 20000
}