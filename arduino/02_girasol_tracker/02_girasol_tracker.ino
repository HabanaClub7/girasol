/*
  Girasol - Solar Tracker
  File:    02_girasol_tracker.ino
  Purpose: Follow the brightest light with a servo using two LDRs, read the
           panel temperature with a thermistor, send readings to Node-RED,
           accept commands back from Node-RED (auto/manual mode, manual angle),
           and let the user steer the panel by hand with a joystick.

  Wiring (voltage dividers for the analog sensors):
    LDR left   : 5V --- LDR --- (A0) --- 10k --- GND      -> read on A0
    LDR right  : 5V --- LDR --- (A1) --- 10k --- GND      -> read on A1
    Thermistor : 5V --- thermistor --- (A3) --- 10k --- GND -> read on A3
    Servo      : orange = signal -> D9 , red = 5V , brown = GND
    Joystick   : +5V -> 5V , GND -> GND , VRx -> A4  (VRy and SW not used)

  Serial OUT (to Node-RED), one line every SEND_MS:
    DATA,<ldrLeft>,<ldrRight>,<tempC>,<angle>

  Serial IN (commands from Node-RED):
    MODE,AUTO      -> panel follows the light automatically
    MODE,MANUAL    -> panel stays where you put it
    ANGLE,<0-180>  -> move the panel to this angle (manual control)

  Author:  Adrián Rubén Alonso Jiménez
*/

#include <Servo.h>

// ---- pins ----
const int LDR_LEFT_PIN   = A0;
const int LDR_RIGHT_PIN  = A1;
const int THERMISTOR_PIN = A3;
const int JOYSTICK_X_PIN = A4;        // joystick left/right axis
const int SERVO_PIN      = 9;

// ---- tuning values ----
const int DEADZONE = 25;              // ignore small differences between the LDRs
const int STEP     = 2;               // degrees the servo moves per correction
const unsigned long SEND_MS = 300;    // how often we send data to Node-RED
const unsigned long MOVE_MS = 40;     // how often we adjust the servo (auto)
const unsigned long JOY_MS  = 30;     // how often we read the joystick

Servo panel;
int angle = 90;                       // current servo angle (0-180)
bool autoMode = true;                 // auto = follow light, manual = fixed angle
int lightOffset = 0;                  // natural LDR difference, measured at startup
String inBuffer = "";                 // builds up one incoming command line
unsigned long lastSend = 0;
unsigned long lastMove = 0;
unsigned long lastJoy  = 0;

void setup() {
  Serial.begin(9600);
  panel.attach(SERVO_PIN);
  panel.write(angle);
  calibrateLight();                   // learn the LDR difference under even light
}

void loop() {
  readCommands();                     // commands coming from Node-RED
  readJoystick();                     // physical manual control
  if (autoMode) trackLight();         // only auto-track when in auto mode
  sendData();                         // report readings to Node-RED
}

// Reads command lines sent from Node-RED, character by character (non-blocking).
void readCommands() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      handleCommand(inBuffer);
      inBuffer = "";
    } else if (c != '\r') {
      inBuffer += c;
    }
  }
}

// Acts on one command: MODE,AUTO / MODE,MANUAL / ANGLE,<0-180>
void handleCommand(String line) {
  line.trim();
  if (line.startsWith("MODE,")) {
    autoMode = (line.substring(5) == "AUTO");
  } else if (line.startsWith("ANGLE,") && !autoMode) {
    int a = line.substring(6).toInt();          // only obey a manual angle in MANUAL mode
    angle = constrain(a, 0, 180);
    panel.write(angle);
  }
}

// Lets the user steer the panel by hand with the joystick.
// Only active in manual mode, so the dashboard switch stays in sync.
void readJoystick() {
  if (autoMode) return;                 // in auto mode the light tracking is in charge
  if (millis() - lastJoy < JOY_MS) return;
  lastJoy = millis();

  int x = analogRead(JOYSTICK_X_PIN);   // 0-1023, centered around 512
  if (x < 400) {                        // pushed left
    angle = constrain(angle - STEP, 0, 180);
    panel.write(angle);
  } else if (x > 600) {                 // pushed right
    angle = constrain(angle + STEP, 0, 180);
    panel.write(angle);
  }
}

// Measures the natural difference between the two LDRs at startup, assuming the
// light is roughly even now. The two sensors are never identical from the
// factory, so we store this baseline and subtract it later. That way the panel
// only reacts to a REAL change in the light, not to the sensors' own mismatch.
void calibrateLight() {
  long sumLeft  = 0;
  long sumRight = 0;
  for (int i = 0; i < 20; i++) {       // average 20 readings to smooth out noise
    sumLeft  += analogRead(LDR_LEFT_PIN);
    sumRight += analogRead(LDR_RIGHT_PIN);
    delay(10);
  }
  lightOffset = (sumLeft - sumRight) / 20;
}

// Turns the panel a little toward whichever side has more light.
void trackLight() {
  if (millis() - lastMove < MOVE_MS) return;
  lastMove = millis();

  int left  = analogRead(LDR_LEFT_PIN);
  int right = analogRead(LDR_RIGHT_PIN);
  int diff  = (left - right) - lightOffset;   // compensate the sensor mismatch

  if (abs(diff) > DEADZONE) {
    if (diff > 0) angle -= STEP;        // more light on the left  -> turn left
    else          angle += STEP;        // more light on the right -> turn right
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
// Beta equation for a 10k NTC thermistor (Beta = 3950, 25 C = 298.15 K).
int readTemperature() {
  int raw = analogRead(THERMISTOR_PIN);
  float resistance = (1023.0 / raw - 1.0) * 10000.0;
  float tempK = 1.0 / (log(resistance / 10000.0) / 3950.0 + 1.0 / 298.15);
  return (int)(tempK - 273.15);
}
