/*
  QuietZone - Study-Room Noise & Light Monitor
  File:    00_board_test.ino
  Purpose: First test. Blinks the built-in LED to confirm that the
           Arduino IDE, the board and the USB/serial connection all work.
  Wiring:  none needed - the UNO has a built-in LED on pin 13 (LED_BUILTIN).
  Author:  <your name>

*/

const unsigned long BLINK_INTERVAL = 500;  // milliseconds between on/off
unsigned long lastToggle = 0;              // when we last changed the LED
bool ledOn = false;                        // current LED state

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("QuietZone board test started");
}

void loop() {
  toggleLedEvery(BLINK_INTERVAL);
}

// Flips the LED on/off every `interval` ms without blocking the loop.
void toggleLedEvery(unsigned long interval) {
  unsigned long now = millis();
  if (now - lastToggle >= interval) {
    lastToggle = now;
    ledOn = !ledOn;
    digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? "LED ON" : "LED OFF");
  }
}
