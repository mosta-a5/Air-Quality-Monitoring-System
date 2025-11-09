#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// OLED config
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Sensors
#define MQ135_PIN A0
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Outputs
#define BUZZER_PIN 5
#define GREEN_LED 9
#define YELLOW_LED 8
#define RED_LED 7

unsigned long lastBeepTime = 0;
bool buzzerState = false;

void setup() {
  Serial.begin(9600);
  dht.begin();

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    while (1);
  }

  // Output pins
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  int mq135Value = analogRead(MQ135_PIN);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  String quality;
  bool isRed = false;
  bool isYellow = false;

  // Determine air quality status
  if (mq135Value < 480) quality = "Good";
  else if (mq135Value < 700) {
    quality = "Moderate";
    isYellow = true;
  } else {
    quality = "Poor";
    isRed = true;
  }

  // Check temp & humidity alerts
  if (temp < 20 || temp > 30 || hum < 30 || hum > 60) isYellow = true;
  if (temp < 15 || temp > 35 || hum < 20 || hum > 80) {
    isRed = true;
    isYellow = false; // override yellow
  }

  // Set LEDs and buzzer
  if (isRed) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);

    // Buzzer beeps every 500ms
    if (millis() - lastBeepTime > 500) {
      buzzerState = !buzzerState;
      digitalWrite(BUZZER_PIN, buzzerState);
      lastBeepTime = millis();
    }
  } else if (isYellow) {
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Serial debug
  Serial.print("Temp: "); Serial.print(temp); Serial.print(" °C, ");
  Serial.print("Humidity: "); Serial.print(hum); Serial.print(" %, ");
  Serial.print("MQ135: "); Serial.print(mq135Value);
  Serial.print(" ("); Serial.print(quality); Serial.println(")");

  // OLED Display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("T: "); display.print(temp); display.print(" C");

  display.setCursor(64, 0);
  display.print("H: "); display.print(hum); display.print(" %");

  display.setCursor(0, 20);
  display.print("Air: "); display.print(mq135Value);

  display.setCursor(0, 35);
  display.print("Status: "); display.print(quality);

  display.display();

  delay(200);  // Keep loop short for smooth buzzer/LED response
}
