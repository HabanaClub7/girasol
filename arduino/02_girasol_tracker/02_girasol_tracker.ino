/*
  Girasol - Solar Tracker
  File:    02_girasol_tracker.ino
  Purpose: Follow the brightest light with a servo using two LDRs, read the
           panel temperature with a thermistor, and send everything to
           Node-RED over the serial port.

  Wiring (voltage dividers for the analog sensors):
    LDR left   : 5V --- LDR --- (A0) --- 10k --- GND      -> read on A0
    LDR right  : 5V --- LDR --- (A1) --- 10k --- GND      -> read on A1
    Thermistor : 5V --- thermistor --- (A2) --- 10k --- GND -> read on A2
    Servo      : orange = signal -> D9 , red = 5V , brown = GND

  Serial output (one line every SEND_MS):
    DATA,<ldrLeft>,<ldrRight>,<tempC>,<angle>
    example: DATA,512,540,23,97

  Author: Adrián Rubén Alonso Jiménez
*/

#include <Servo.h>

// ---- pins ----
const int LDR_LEFT_PIN   = A0;
const int LDR_RIGHT_PIN  = A1;
const int THERMISTOR_PIN = A3;
const int SERVO_PIN      = 9;

// ---- tuning values ----
const int DEADZONE = 15;              // ignore tiny differences between the LDRs
const int STEP     = 2;               // degrees the servo moves per correction
const unsigned long SEND_MS = 300;    // how often we send data to Node-RED
const unsigned long MOVE_MS = 40;     // how often we adjust the servo

Servo panel;
int angle = 90;                       // current servo angle (0-180), start centered
unsigned long lastSend = 0;
unsigned long lastMove = 0;

void setup() {
  Serial.begin(9600);
  panel.attach(SERVO_PIN);
  panel.write(angle);
}

void loop() {
  trackLight();   // move the panel toward the light
  sendData();     // report the readings to Node-RED
}

// Turns the panel a little toward whichever side has more light.
void trackLight() {
  if (millis() - lastMove < MOVE_MS) return;
  lastMove = millis();

  int left  = analogRead(LDR_LEFT_PIN);
  int right = analogRead(LDR_RIGHT_PIN);
  int diff  = left - right;

  // Only move if the difference is big enough (avoids constant jitter).
  if (abs(diff) > DEADZONE) {
    if (diff > 0) angle -= STEP;   // more light on the left  -> turn left
    else          angle += STEP;   // more light on the right -> turn right
    angle = constrain(angle, 0, 180);
    panel.write(angle);
  }
}

// Sends one data line to Node-RED: DATA,left,right,tempC,angle
void sendData() {
  if (millis() - lastSend < SEND_MS) return;
  lastSend = millis();

  int left  = analogRead(LDR_LEFT_PIN);
  int right = analogRead(LDR_RIGHT_PIN);
  int tempC = readTemperature();

  Serial.print("DATA,");
  Serial.print(left);  Serial.print(",");
  Serial.print(right); Serial.print(",");
  Serial.print(tempC); Serial.print(",");
  Serial.println(angle);
}

// Reads the thermistor and returns an approximate temperature in Celsius.
// Uses the Beta equation for a 10k NTC thermistor (Beta = 3950, 25 C = 298.15 K).
int readTemperature() {
  int raw = analogRead(THERMISTOR_PIN);
  float resistance = (1023.0 / raw - 1.0) * 10000.0;              // thermistor ohms
  float tempK = 1.0 / (log(resistance / 10000.0) / 3950.0 + 1.0 / 298.15);
  return (int)(tempK - 273.15);
}
