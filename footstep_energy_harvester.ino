#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Display settings (128x64 I2C)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pin definitions
const int CAP_PIN   = A0;  // Supercapacitor voltage (voltage stored)
const int PIEZO_PIN = A1;  // Raw piezo pulse / step trigger
const int OUT_PIN   = A2;  // Load / output voltage (voltage used)
const int LED_PIN   = 8;   // Indicator LED pin

// Calibration & system constants
const float VREF      = 5.0;   // Arduino Uno 5V reference
const float CAP_F     = 0.47;  // Supercapacitor value in Farads (update if using 0.1F or 1.0F)
const int   STEP_TH   = 100;   // ADC threshold (~0.5V) for step detection
const float LED_ON_V  = 2.5;   // LED turns ON above this stored voltage

// Tracking variables
unsigned long steps = 0;
unsigned long lastStep = 0;
unsigned long lastUpdate = 0;
float prevV = 0.0;
float energyUsed_mJ = 0.0;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found! Continuing with Serial Monitor only.");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("FOOTSTEP GENERATOR");
    display.println("Initializing...");
    display.display();
    delay(1000);
  }

  prevV = analogRead(CAP_PIN) * VREF / 1023.0;
  Serial.println("Footstep Energy Harvester Started");
}

void loop() {
  // 1. Step detection with 300 ms debounce
  int p = analogRead(PIEZO_PIN);
  if (p > STEP_TH && (millis() - lastStep > 300)) {
    steps++;
    lastStep = millis();
  }

  // 2. Read stored voltage (supercapacitor) and output voltage (load/used)
  float vStored = analogRead(CAP_PIN) * VREF / 1023.0;
  float vUsed   = analogRead(OUT_PIN) * VREF / 1023.0;

  // 3. Calculate stored energy: E = 0.5 * C * V^2 (converted to mJ)
  float energyStored_mJ = 0.5 * CAP_F * vStored * vStored * 1000.0;

  // 4. Drive indicator LED when stored voltage exceeds threshold
  bool ledOn = (vStored > LED_ON_V);
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

  // 5. Update OLED and Serial Monitor every 500 ms
  if (millis() - lastUpdate >= 500) {
    lastUpdate = millis();

    // Estimate cumulative energy discharged/used when voltage drops
    if (vStored < prevV - 0.01) {
      float ePrev = 0.5 * CAP_F * prevV * prevV * 1000.0;
      energyUsed_mJ += (ePrev - energyStored_mJ);
    }
    prevV = vStored;

    // Serial Monitor output
    Serial.print("Steps: ");
    Serial.print(steps);
    Serial.print(" | V_Stored: ");
    Serial.print(vStored, 2);
    Serial.print(" V | V_Used: ");
    Serial.print(vUsed, 2);
    Serial.print(" V | E_Stored: ");
    Serial.print(energyStored_mJ, 2);
    Serial.print(" mJ | E_Used: ");
    Serial.print(energyUsed_mJ, 2);
    Serial.println(" mJ");

    // OLED output
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("FOOTSTEP GENERATOR");
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    display.setCursor(0, 15);
    display.print("Steps   : ");
    display.println(steps);

    display.setCursor(0, 27);
    display.print("Stored  : ");
    display.print(vStored, 2);
    display.println(" V");

    display.setCursor(0, 39);
    display.print("Used    : ");
    display.print(vUsed, 2);
    display.println(" V");

    display.setCursor(0, 51);
    display.print("E: ");
    display.print(energyStored_mJ, 1);
    display.print("mJ | LED:");
    display.println(ledOn ? "ON" : "OFF");

    display.display();
  }
}
