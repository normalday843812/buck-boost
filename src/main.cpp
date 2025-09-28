#include <Arduino.h>

// Pins
const int PIN_BUTTON = 25;
const int PIN_RELAY  = 23;

const bool RELAY_ACTIVE_HIGH = true;

const unsigned long DEBOUNCE_MS = 30;

bool latched = false;
bool stable = HIGH;
bool lastReading = HIGH;
unsigned long lastEdgeMs = 0;

inline void setRelay(bool on) {
  bool level = RELAY_ACTIVE_HIGH ? (on ? HIGH : LOW) : (on ? LOW : HIGH);
  digitalWrite(PIN_RELAY, level);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_RELAY, OUTPUT);
  setRelay(false);
  Serial.println("Relay control ready. Press button to toggle power.");
}

void loop() {
  bool reading = digitalRead(PIN_BUTTON);
  unsigned long now = millis();

  if (reading != lastReading) {
    lastReading = reading;
    lastEdgeMs = now;
  }

  if ((now - lastEdgeMs) > DEBOUNCE_MS && reading != stable) {
    stable = reading;
    if (stable == LOW) {
      latched = !latched;
      setRelay(latched);
      Serial.printf("POWER %s\n", latched ? "ON" : "OFF");
    }
  }
}
