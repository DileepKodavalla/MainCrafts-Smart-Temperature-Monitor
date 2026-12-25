// Smart Temperature Monitor - MainCrafts Task 1 (ESP32 + Wokwi)
#include <Arduino.h>
#include <math.h>

constexpr int PIN_TEMP_ADC = 34;   // NTC divider output -> GPIO34 (ADC1_CH6)
constexpr int PIN_LED_OK   = 25;   // Green LED  -> GPIO25
constexpr int PIN_LED_WARN = 26;   // Yellow LED -> GPIO26
constexpr int PIN_LED_CRIT = 27;   // Red LED    -> GPIO27
constexpr int PIN_BUZZER   = 14;   // Buzzer     -> GPIO14

constexpr float BETA = 3950.0f;
constexpr int ADC_MAX = 4095;
constexpr float TEMP_WARN_C = 32.0f;
constexpr float TEMP_CRIT_C = 38.0f;
constexpr float HYSTERESIS_C = 1.5f;

constexpr unsigned long SAMPLE_PERIOD_MS = 1000UL;
constexpr unsigned long ALARM_PERIOD_MS  = 400UL;

enum class AlertState { NORMAL, WARNING, CRITICAL };

AlertState currentState = AlertState::NORMAL;
unsigned long lastSampleMs = 0;
unsigned long lastAlarmMs  = 0;
bool buzzerOn = false;
float filteredTempC = 25.0f;

float readTemperatureC() {
  long sum = 0;
  constexpr int samples = 8;
  for (int i = 0; i < samples; ++i) {
    sum += analogRead(PIN_TEMP_ADC);
  }

  float avgAdc = static_cast<float>(sum) / samples;
  avgAdc = constrain(avgAdc, 1.0f, static_cast<float>(ADC_MAX - 1));

  const float steinhart = log((static_cast<float>(ADC_MAX) / avgAdc) - 1.0f) / BETA +
                          (1.0f / 298.15f);
  return (1.0f / steinhart) - 273.15f;
}

void updateOutputs(AlertState state) {
  digitalWrite(PIN_LED_OK,   state == AlertState::NORMAL   ? HIGH : LOW);
  digitalWrite(PIN_LED_WARN, state == AlertState::WARNING  ? HIGH : LOW);
  digitalWrite(PIN_LED_CRIT, state == AlertState::CRITICAL ? HIGH : LOW);

  if (state == AlertState::CRITICAL) {
    const unsigned long now = millis();
    if (now - lastAlarmMs >= ALARM_PERIOD_MS) {
      lastAlarmMs = now;
      buzzerOn = !buzzerOn;
      if (buzzerOn) {
        tone(PIN_BUZZER, 2000);
      } else {
        noTone(PIN_BUZZER);
      }
    }
  } else {
    buzzerOn = false;
    noTone(PIN_BUZZER);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_LED_OK, OUTPUT);
  pinMode(PIN_LED_WARN, OUTPUT);
  pinMode(PIN_LED_CRIT, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  analogSetAttenuation(ADC_11db);
  filteredTempC = readTemperatureC();

  Serial.println("Smart Temperature Monitor Initialized (Wokwi ESP32)");
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSampleMs >= SAMPLE_PERIOD_MS) {
    lastSampleMs = now;

    const float rawC = readTemperatureC();
    filteredTempC = 0.25f * rawC + 0.75f * filteredTempC;

    if (currentState == AlertState::NORMAL) {
      if (filteredTempC >= TEMP_WARN_C) {
        currentState = AlertState::WARNING;
      }
    } else if (currentState == AlertState::WARNING) {
      if (filteredTempC >= TEMP_CRIT_C) {
        currentState = AlertState::CRITICAL;
      } else if (filteredTempC < (TEMP_WARN_C - HYSTERESIS_C)) {
        currentState = AlertState::NORMAL;
      }
    } else if (currentState == AlertState::CRITICAL) {
      if (filteredTempC < (TEMP_CRIT_C - HYSTERESIS_C)) {
        currentState = AlertState::WARNING;
      }
    }

    Serial.print("T_C=");
    Serial.print(filteredTempC, 2);
    Serial.print(", STATE=");
    Serial.println(
      currentState == AlertState::CRITICAL ? "CRITICAL" :
      currentState == AlertState::WARNING  ? "WARNING"  : "NORMAL"
    );
  }

  updateOutputs(currentState);
}
