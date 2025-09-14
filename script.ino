#include <Arduino.h>

static const int ADC_PIN = 39;   // GPIO39 = ADC1_CH3
static const int SAMPLES = 16;   // average a few samples

// Expected raw counts (12-bit, 0..4095)
static const int tapCounts[5] = {
  820,   // B1 ~0.66V
  1640,  // B2 ~1.32V
  2460,  // B3 ~1.98V
  3280,  // B4 ~2.64V
  4095   // B5 ~3.3V (rail)
};

// Thresholds halfway between taps
static const int THR_NONE_MAX = 300;  // below = none
static const int THR12 = (tapCounts[0] + tapCounts[1]) / 2;
static const int THR23 = (tapCounts[1] + tapCounts[2]) / 2;
static const int THR34 = (tapCounts[2] + tapCounts[3]) / 2;
static const int THR45 = (tapCounts[3] + tapCounts[4]) / 2;

int readAvgRaw(int n = SAMPLES) {
  uint32_t sum = 0;
  for (int i = 0; i < n; i++) {
    sum += analogRead(ADC_PIN);
    delayMicroseconds(400);
  }
  return (int)(sum / n);
}

int detectButton(int v) {
  if (v < THR_NONE_MAX) return 0;     // none
  if (v < THR12) return 1;
  if (v < THR23) return 2;
  if (v < THR34) return 3;
  if (v < THR45) return 4;
  return 5;                           // top = 3.3 V
}

void setup() {
  Serial.begin(115200);
  delay(200);
  analogSetWidth(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);

  Serial.println(F("\nESP32 5-button ladder on GPIO39"));
  Serial.println(F("RAW value / mV / detected button\n"));
}

void loop() {
  int raw = readAvgRaw();
  float mv = (raw / 4095.0f) * 3300.0f;
  int btn = detectButton(raw);

  Serial.print(F("RAW="));
  Serial.print(raw);
  Serial.print(F("  ~"));
  Serial.print(mv, 0);
  Serial.print(F(" mV  -> "));

  if (btn == 0) Serial.println(F("Button: NONE"));
  else {
    Serial.print(F("Button: "));
    Serial.println(btn);
  }
  delay(50);
}
