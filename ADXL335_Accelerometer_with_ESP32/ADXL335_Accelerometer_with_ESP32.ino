/*
 * ADXL335 3-Axis Accelerometer Interfacing with ESP32
 * Channel: IoT Bhai
 * 
 * Wiring:
 *   ADXL335 VCC  → ESP32 3.3V
 *   ADXL335 GND  → ESP32 GND
 *   ADXL335 X    → ESP32 GPIO34
 *   ADXL335 Y    → ESP32 GPIO35
 *   ADXL335 Z    → ESP32 GPIO32
 */

// Pin definitions
#define X_PIN 34
#define Y_PIN 35
#define Z_PIN 32

// ADXL335 constants (at 3.3V supply)
#define ZERO_G_VOLTAGE 1.65    // Voltage at 0g
#define SENSITIVITY    0.330   // 330mV per g
#define ADC_MAX        4095.0
#define V_REF          3.3

// Smoothing
#define SAMPLES 10

float readAxis(int pin) {
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }
  float avg = sum / (float)SAMPLES;
  float voltage = (avg / ADC_MAX) * V_REF;
  float gForce = (voltage - ZERO_G_VOLTAGE) / SENSITIVITY;
  return gForce;
}

void setup() {
  Serial.begin(115200);
  
  // Set ADC resolution (ESP32 default is 12-bit)
  analogReadResolution(12);
  
  // Set attenuation for full 0-3.3V range
  analogSetAttenuation(ADC_11db);

  Serial.println("ADXL335 Accelerometer - IoT Bhai");
  Serial.println("================================");
  delay(1000);
}

void loop() {
  float xG = readAxis(X_PIN);
  float yG = readAxis(Y_PIN);
  float zG = readAxis(Z_PIN);

  // Calculate tilt angles (degrees)
  float roll  = atan2(yG, zG) * 180.0 / PI;
  float pitch = atan2(-xG, sqrt(yG * yG + zG * zG)) * 180.0 / PI;

  // Print for Serial Monitor
  Serial.print("X: "); Serial.print(xG, 2); Serial.print("g");
  Serial.print(" | Y: "); Serial.print(yG, 2); Serial.print("g");
  Serial.print(" | Z: "); Serial.print(zG, 2); Serial.print("g");
  Serial.print(" | Roll: "); Serial.print(roll, 1); Serial.print("°");
  Serial.print(" | Pitch: "); Serial.print(pitch, 1); Serial.println("°");

  // Print for Serial Plotter (comma-separated)
  // Uncomment these and comment above block to use Serial Plotter
  // Serial.print(xG); Serial.print(",");
  // Serial.print(yG); Serial.print(",");
  // Serial.println(zG);

  delay(100);
}