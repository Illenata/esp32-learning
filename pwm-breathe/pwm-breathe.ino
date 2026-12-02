#pragma GCC diagnostic warning "-Wconversion"

const int LED_PIN = 26;
const int BUTTON_PIN = 27;

const unsigned long STEP_MS = 4;
const unsigned long DEBOUNCE_MS = 30;
const uint8_t BRIGHTNESS_MAX = 255;
const uint16_t PWM_MAX = 4095;

bool isGammaMode = false;

uint8_t brightness = 0;
unsigned long lastStepMs = 0;

bool debounce(bool isPressed) {
  unsigned long nowMs = millis();
  static unsigned long lastPressedMs = 0;
  static bool prevState = false;
  static bool stableState = false;
  bool wasReleased = false;

  if (prevState != isPressed) {
    lastPressedMs = nowMs;
  }

  if (isPressed != stableState && nowMs - lastPressedMs >= DEBOUNCE_MS) {
    stableState = isPressed;

    if (!isPressed) {
      wasReleased = true;
    }
  }

  prevState = isPressed;

  return wasReleased;
}

uint16_t gammaCorrect(uint8_t linear) {
  return static_cast<uint16_t>(round(PWM_MAX * pow(((double)linear / BRIGHTNESS_MAX), 2.2)));
}

uint16_t getLinear(uint8_t linear) {
  return static_cast<uint16_t>(round(PWM_MAX * ((double)linear / BRIGHTNESS_MAX)));
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  analogWriteResolution(LED_PIN, 12);
}

void ledBreathe() {
  unsigned long now = millis();
  static bool isBrightnessGrow = true;

  if (now - lastStepMs >= STEP_MS) {
    lastStepMs = now;

    if (isBrightnessGrow) {
      ++brightness;
    } else {
      --brightness;
    }

    if (brightness == BRIGHTNESS_MAX) {
      isBrightnessGrow = false;
    } else if (brightness == 0) {
      isBrightnessGrow = true;
    }

    uint16_t pwm = isGammaMode ? gammaCorrect(brightness) : getLinear(brightness);
    analogWrite(LED_PIN, pwm);
  }
}

void loop() {
  bool isPressed = digitalRead(BUTTON_PIN) == LOW;
  bool wasReleased = debounce(isPressed);

  if (wasReleased) {
    isGammaMode = !isGammaMode;
  }

  ledBreathe();
}