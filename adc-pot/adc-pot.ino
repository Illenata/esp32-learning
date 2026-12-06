#pragma GCC diagnostic warning "-Wconversion"

const int LED_PIN = 26;
const int POT_POWER_PIN = 25;
const uint8_t POT_PIN = 34;

const unsigned long PRINT_MS = 100;
const uint16_t ADC_MAX = 4095;
const uint16_t PWM_MAX = 4095;
const uint8_t SAMPLE_COUNT = 16;

void setup() {
  Serial.begin(115200);
  pinMode(POT_POWER_PIN, OUTPUT);
  digitalWrite(POT_POWER_PIN, HIGH);
  analogWriteResolution(LED_PIN, 12);
}

uint16_t gammaCorrect(uint16_t input, uint16_t inputMax) {
  return static_cast<uint16_t>(round(PWM_MAX * pow(((double)input / inputMax), 2.2)));
}

uint16_t readAveraged(uint8_t pin, uint8_t sampleCount) {
  uint32_t sum = 0;

  for (int i = 0; i < sampleCount; i++) {
    uint16_t raw = analogRead(pin);
    sum += raw;
  }

  return static_cast<uint16_t>(sum / sampleCount);
}

void loop() {
  uint16_t raw = analogRead(POT_PIN);
  uint16_t averaged = readAveraged(POT_PIN, SAMPLE_COUNT);
  uint16_t pwm = gammaCorrect(averaged, ADC_MAX);

  static unsigned long lastPrintMs = 0;
  unsigned long now = millis();

  if (now - lastPrintMs >= PRINT_MS) {
    lastPrintMs = now;
    Serial.printf("raw:%u,avg:%u\n", raw, averaged);
  }

  analogWrite(LED_PIN, pwm);
}