#include <Adafruit_TinyUSB.h>
#include <MIDI.h>
#include <Adafruit_NeoPixel.h>

namespace {

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_VELOCITY = 100;
constexpr uint8_t TOUCH_COUNT = 7;
constexpr uint16_t TOUCH_THRESHOLD_DELTA = 18;
constexpr uint8_t TOUCH_DEBOUNCE_SAMPLES = 3;
constexpr uint32_t BUTTON_DEBOUNCE_MS = 25;
constexpr uint32_t SCAN_INTERVAL_MS = 5;

constexpr uint8_t TOUCH_PINS[TOUCH_COUNT] = {7, 8, 9, 10, 11, 12, 13};
constexpr uint8_t KEY_NOTES[TOUCH_COUNT] = {60, 61, 62, 63, 64, 65, 66};
constexpr uint8_t SLIDER_PINS[2] = {1, 2};
constexpr uint8_t SLIDER_CC[2] = {1, 74};
constexpr uint8_t BUTTON_PINS[3] = {4, 5, 6};
constexpr uint8_t BUTTON_CC[3] = {20, 21, 22};
constexpr uint8_t ENCODER_A_PIN = 44;
constexpr uint8_t ENCODER_B_PIN = 43;
constexpr uint8_t ENCODER_CC = 23;
constexpr uint8_t PIXEL_PIN = 3;

Adafruit_USBD_MIDI usbMidi;
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usbMidi, midi);
Adafruit_NeoPixel pixel(1, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

struct TouchKey {
  uint16_t baseline = 0;
  bool pressed = false;
  bool candidatePressed = false;
  uint8_t candidateSamples = 0;
};

struct Button {
  bool stablePressed = false;
  bool lastReading = false;
  uint32_t lastChangeMs = 0;
};

TouchKey keys[TOUCH_COUNT];
Button buttons[3];
int lastSliderValue[2] = {-1, -1};
uint8_t encoderState = 0;
int8_t encoderQuarterSteps = 0;
uint8_t encoderValue = 64;
uint32_t lastScanMs = 0;

void calibrateTouchKeys() {
  constexpr uint8_t samples = 32;
  uint32_t totals[TOUCH_COUNT] = {};

  for (uint8_t sample = 0; sample < samples; ++sample) {
    for (uint8_t i = 0; i < TOUCH_COUNT; ++i) {
      totals[i] += touchRead(TOUCH_PINS[i]);
    }
    delay(5);
  }

  for (uint8_t i = 0; i < TOUCH_COUNT; ++i) {
    keys[i].baseline = totals[i] / samples;
  }
}

void scanTouchKeys() {
  bool anyPressed = false;

  for (uint8_t i = 0; i < TOUCH_COUNT; ++i) {
    TouchKey &key = keys[i];
    const uint16_t reading = touchRead(TOUCH_PINS[i]);
    const int32_t difference = static_cast<int32_t>(reading) - key.baseline;
    const bool touched = abs(difference) >= TOUCH_THRESHOLD_DELTA;

    if (touched == key.candidatePressed) {
      if (key.candidateSamples < TOUCH_DEBOUNCE_SAMPLES) {
        ++key.candidateSamples;
      }
    } else {
      key.candidatePressed = touched;
      key.candidateSamples = 1;
    }

    if (key.candidateSamples >= TOUCH_DEBOUNCE_SAMPLES &&
        key.pressed != key.candidatePressed) {
      key.pressed = key.candidatePressed;
      if (key.pressed) {
        midi.sendNoteOn(KEY_NOTES[i], MIDI_VELOCITY, MIDI_CHANNEL);
      } else {
        midi.sendNoteOff(KEY_NOTES[i], 0, MIDI_CHANNEL);
      }
    }

    if (!key.pressed) {
      const int32_t baselineCorrection =
          (static_cast<int32_t>(reading) - key.baseline) / 128;
      key.baseline += baselineCorrection;
    } else {
      anyPressed = true;
    }
  }

  pixel.setPixelColor(0, anyPressed ? pixel.Color(40, 20, 0)
                                    : pixel.Color(0, 0, 12));
  pixel.show();
}

void scanButtons(uint32_t now) {
  for (uint8_t i = 0; i < 3; ++i) {
    Button &button = buttons[i];
    const bool reading = digitalRead(BUTTON_PINS[i]) == LOW;

    if (reading != button.lastReading) {
      button.lastReading = reading;
      button.lastChangeMs = now;
    }

    if (reading != button.stablePressed &&
        now - button.lastChangeMs >= BUTTON_DEBOUNCE_MS) {
      button.stablePressed = reading;
      midi.sendControlChange(BUTTON_CC[i], reading ? 127 : 0, MIDI_CHANNEL);
    }
  }
}

void scanSliders() {
  for (uint8_t i = 0; i < 2; ++i) {
    const uint8_t value = map(analogRead(SLIDER_PINS[i]), 0, 4095, 0, 127);
    if (lastSliderValue[i] < 0 ||
        abs(static_cast<int>(value) - lastSliderValue[i]) >= 2) {
      midi.sendControlChange(SLIDER_CC[i], value, MIDI_CHANNEL);
      lastSliderValue[i] = value;
    }
  }
}

void scanEncoder() {
  static const int8_t transitions[16] = {
      0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  const uint8_t currentState =
      (digitalRead(ENCODER_A_PIN) << 1) | digitalRead(ENCODER_B_PIN);

  encoderQuarterSteps +=
      transitions[(encoderState << 2) | currentState];
  encoderState = currentState;

  if (encoderQuarterSteps >= 4 || encoderQuarterSteps <= -4) {
    const int8_t direction = encoderQuarterSteps > 0 ? 1 : -1;
    encoderQuarterSteps = 0;
    encoderValue = constrain(static_cast<int>(encoderValue) + direction, 0, 127);
    midi.sendControlChange(ENCODER_CC, encoderValue, MIDI_CHANNEL);
  }
}

}  // namespace

void setup() {
  analogReadResolution(12);
  for (uint8_t i = 0; i < 3; ++i) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    buttons[i].lastReading = digitalRead(BUTTON_PINS[i]) == LOW;
    buttons[i].stablePressed = buttons[i].lastReading;
  }

  pinMode(ENCODER_A_PIN, INPUT_PULLUP);
  pinMode(ENCODER_B_PIN, INPUT_PULLUP);
  encoderState =
      (digitalRead(ENCODER_A_PIN) << 1) | digitalRead(ENCODER_B_PIN);

  pixel.begin();
  pixel.setBrightness(24);
  pixel.clear();
  pixel.show();

  calibrateTouchKeys();
  midi.begin(MIDI_CHANNEL);
  midi.turnThruOff();
}

void loop() {
  const uint32_t now = millis();
  if (now - lastScanMs < SCAN_INTERVAL_MS) {
    return;
  }
  lastScanMs = now;

  scanTouchKeys();
  scanButtons(now);
  scanSliders();
  scanEncoder();
}
