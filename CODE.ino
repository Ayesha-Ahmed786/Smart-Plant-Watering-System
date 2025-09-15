#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <Adafruit_BMP280.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Adafruit_BMP280 bmp;

const int trigPin = 8;
const int echoPin = 9;
const int ledPin = 7;
const int relayPin = 12;
const int buzzerPin = 10;
const int moisturePin = A0;

const int bucketHeight = 16;           // Height of water container
const int lowWaterThreshold = 6;       // Water alert threshold
const int moistureThreshold = 180;     // Dry soil threshold

bool motorActive = false;
unsigned long motorStartTime = 0;

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  if (!bmp.begin(0x76)) {
    Serial.println("BMP280 not found!");
  } else {
    Serial.println("BMP280 OK");
  }

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(relayPin, HIGH); // Motor OFF
  tone(buzzerPin, 1000, 200);
  delay(500);
}

void loop() {
  // --- Sensor Readings ---
  float temp = bmp.readTemperature();
  float pres = bmp.readPressure() / 100.0F;

  // Ultrasonic distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  float distance = duration * 0.034 / 2;
  float waterLevel = bucketHeight - distance;

  // Moisture reading
  int moisture = analogRead(moisturePin);

  // --- Serial Monitor ---
  Serial.print("Temp: "); Serial.print(temp); Serial.println(" C");
  Serial.print("Pressure: "); Serial.print(pres); Serial.println(" hPa");
  Serial.print("Water Level: "); Serial.print(waterLevel); Serial.println(" cm");
  Serial.print("Moisture: "); Serial.println(moisture);

  // --- OLED Display ---
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("T: "); display.print(temp, 1); display.println("C");
  display.print("P: "); display.print(pres, 1); display.println("hPa");
  display.print("W: "); display.print(waterLevel, 1); display.println("cm");
  display.print("M: "); display.println(moisture);
  display.display();

  // --- LED Blink ---
  digitalWrite(ledPin, HIGH);
  delay(100);
  digitalWrite(ledPin, LOW);

  // --- Buzzer Warning ---
  if (waterLevel < lowWaterThreshold) {
    Serial.println("!! LOW WATER LEVEL !!");
    tone(buzzerPin, 1000);
    delay(2000);
    noTone(buzzerPin);
  }

  // --- Relay (Motor) Logic ---
 if (moisture > moistureThreshold) {
  if (!motorActive) {
    Serial.println("Soil dry — Turning ON motor");
    digitalWrite(relayPin, LOW); // Motor ON
    motorActive = true;
  }
} else {
  if (motorActive) {
    Serial.println("Soil is moist — Turning OFF motor");
    digitalWrite(relayPin, HIGH); // Motor OFF
    motorActive = false;
  }
}

  delay(500); // Reduce loop delay for faster response
}
