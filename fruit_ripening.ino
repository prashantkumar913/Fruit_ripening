
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP280.h>

// ---------------- PIN CONFIGURATION ----------------

#define MQ2_PIN 34

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// ---------------- SENSOR OBJECTS ----------------

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

Adafruit_BMP280 bmp;

// ---------------- VARIABLES ----------------

const int TOTAL_READINGS = 60;

int mq2Readings[TOTAL_READINGS];

float averageADC = 0;
float temperature = 0;
float pressure = 0;

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  Wire.begin(21, 22);

  analogReadResolution(12);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (1);
  }

  if (!bmp.begin(0x76)) {
    Serial.println("BMP280 not found!");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);

  display.println("FRUIT RIPENESS");
  display.println("SCREENING SYSTEM");
  display.println();
  display.println("Waiting for START");

  display.display();

  Serial.println();
  Serial.println("FRUIT RIPENESS SCREENING SYSTEM");
  Serial.println("Type START and press Enter to begin.");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  if (Serial.available()) {

    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();

    if (command == "START") {

      runFruitTest();

    }
    else {

      Serial.println("Invalid command.");
      Serial.println("Type START to begin.");

    }
  }
}

// ---------------- FRUIT TEST FUNCTION ----------------

void runFruitTest() {

  long totalADC = 0;

  Serial.println();
  Serial.println("Starting Fruit Test...");
  Serial.println("Time_s,MQ2_ADC,Temperature_C,Pressure_hPa");

  display.clearDisplay();
  display.setCursor(0, 10);
  display.setTextSize(1);

  display.println("FRUIT TEST STARTED");
  display.println("Collecting 60 samples");

  display.display();

  // Collect 60 readings

  for (int i = 0; i < TOTAL_READINGS; i++) {

    int adcValue = analogRead(MQ2_PIN);

    mq2Readings[i] = adcValue;

    totalADC += adcValue;

    temperature = bmp.readTemperature();
    pressure = bmp.readPressure() / 100.0;

    Serial.print(i);
    Serial.print(",");
    Serial.print(adcValue);
    Serial.print(",");
    Serial.print(temperature);
    Serial.print(",");
    Serial.println(pressure);

    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);

    display.println("FRUIT SCREENING");

    display.print("Sample: ");
    display.print(i + 1);
    display.println("/60");

    display.print("MQ2 ADC: ");
    display.println(adcValue);

    display.print("Temp: ");
    display.print(temperature);
    display.println(" C");

    display.print("Pressure: ");
    display.print(pressure);
    display.println(" hPa");

    display.display();

    delay(1000);
  }

  // ---------------- CALCULATE AVERAGE ----------------

  averageADC = (float)totalADC / TOTAL_READINGS;

  Serial.println();
  Serial.print("Average MQ2 ADC: ");
  Serial.println(averageADC, 2);

  // ---------------- CLASSIFICATION ----------------

  String fruitStatus;

  if (averageADC <= 24) {

    fruitStatus = "NATURALLY UNRIPE";

  }

  else if (averageADC <= 49) {

    fruitStatus = "NATURALLY RIPENED";

  }

  else if (averageADC <= 100) {

    fruitStatus = "PERFECTLY RIPENED";

  }

  else if (averageADC <= 200) {

    fruitStatus = "NATURALLY OVERRIPE";

  }

  else {

    fruitStatus = "OVERRIPE - NOT GOOD TO EAT";

  }

  // ---------------- SERIAL OUTPUT ----------------

  Serial.println("----------------------------");
  Serial.print("FINAL AVERAGE: ");
  Serial.println(averageADC, 2);

  Serial.print("FRUIT STATUS: ");
  Serial.println(fruitStatus);

  Serial.println("----------------------------");

  // ---------------- OLED OUTPUT ----------------

  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);

  display.println("FRUIT RESULT");
  display.println();

  display.print("AVG ADC: ");
  display.println(averageADC, 2);

  display.println();
  display.println(fruitStatus);

  display.display();

  Serial.println("Test completed.");
  Serial.println("Type START to test again.");
}
