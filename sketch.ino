#include <math.h>

const int potPin = 34;
const int ldrPin = 35;
const int ntcPin = 32;
const int ledPin = 5;

const float VCC = 3.3;
const float R_FIXED = 10000.0; // fixed resistor in divider

// Steinhart–Hart coefficients (example for a 10k NTC, Beta ~3950)
// Replace with values from your thermistor datasheet
const float A = 1.009249522e-03;
const float B = 2.378405444e-04;
const float C = 2.019202697e-07;

void setup() {
  Serial.begin(115200);
  ledcAttach(ledPin, 5000, 8); // PWM setup
}

void loop() {
  int pot = analogRead(potPin);
  int ldr = analogRead(ldrPin);
  int ntc = analogRead(ntcPin);

  // Potentiometer → Brightness
  int brightness = map(pot, 0, 4095, 0, 255);

  // LDR → Lux
  float vLDR = ldr * (VCC / 4095.0);
  float rLDR = (VCC - vLDR) * R_FIXED / vLDR;
  float lux = 500 / (rLDR / 1000.0);

  // Auto LED control
  if (lux < 100) {
    ledcWrite(ledPin, brightness);
  } else {
    ledcWrite(ledPin, 0);
  }

  // NTC Temperature using Steinhart–Hart
  float vNTC = ntc * (VCC / 4095.0);
  if (vNTC <= 0.01) vNTC = 0.01;

  float rNTC = (vNTC * R_FIXED) / (VCC - vNTC);

  float num = 6.16;
  

  float logR = log(rNTC);
  float tempK = 1.0 / (A + B * logR + C * pow(logR, 3));
  float tempC = (tempK - 273.15);
  float showTemp = (tempC - num);


  // FINAL OUTPUT FORMAT
  Serial.print("Potentiometer: ");
  Serial.print(pot);
  Serial.print(" | LDR: ");
  Serial.print(ldr);
  Serial.print(" | LDR LUX: ");
  Serial.print(lux);
  Serial.print(" | NTC TEMP: ");
  Serial.print(showTemp);
  Serial.println(" °C");

  delay(500);
}
