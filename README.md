# Girasol - Solar Tracker

**Author:** Adrián Rubén Alonso Jiménez
**Tier:** 2

## Concept

Girasol is a solar tracker, like a mechanical sunflower. It uses two light
sensors (LDRs) with a cardboard fin between them to detect which side is
brighter, and a servo turns the panel toward the light. It also measures the
panel temperature with a thermistor, because solar panels lose efficiency when
they get too hot.

Everything is shown on a Node-RED dashboard that updates live. You can also
control the panel from the dashboard (auto/manual mode, manual angle) or by hand
with a joystick.

It's a small demo of how a real solar tracker works and what information matters
to someone running solar panels: where the light is, how strong it is, and
whether the panel is overheating.

## Tier 2 checklist

- [x] At least 2 different sensors (2x LDR for light, thermistor for temperature)
- [x] An actuator that reacts to the data (servo turns the panel)
- [x] Arduino sends data over serial, Node-RED validates it with a regex
- [x] Dashboard with live chart + gauges
- [x] Live statistics (average light, max light, light trend)
- [x] Threshold alerts (low light, high temperature)
- [x] Raw value (0-1023) shown next to the converted value
- [x] 3 input components, one not seen in class (joystick)
- [x] Two-way control (auto/manual switch, manual angle slider -> servo)
- [x] Adjustable thresholds from the dashboard (light and temperature)
- [x] Dashboard split into 3 tabs (Live, Stats, Settings)
- [x] Custom HTML/CSS styling in a template node
- [x] Code split into functions and commented

## Live statistics

- **Average light** - a moving average of the combined light level over the last
  readings. It smooths out the noise so you see the real light level instead of
  every small jump.
- **Max light** - the brightest level recorded since the last reset. There's a
  reset button to start measuring again.
- **Light trend** - shows whether the light is rising, falling or stable, by
  comparing the current reading with the previous one.

These tell the user how much light the panel is getting, how strong the best
moment was, and whether the light is going up or down right now.

## How to run

1. Open `arduino/02_girasol_tracker/02_girasol_tracker.ino` in the Arduino IDE.
   It uses the `Servo.h` library (already included with the IDE).
2. Connect the Arduino by USB and upload the sketch. My port is **COM3** - yours
   may be different (check Tools > Port).
3. Close the Arduino IDE so the serial port is free.
4. Start Node-RED and open `http://127.0.0.1:1880/ui`.
5. Node-RED nodes used (also listed in `node-red/nodes.txt`):
   - `node-red-dashboard`
   - `node-red-node-serialport`
6. If you need to, import `node-red/flows.json` and set the serial node to your
   Arduino's COM port at **9600 baud**.

Tip: power it up under even light so the light sensors calibrate correctly at
startup.

## Wiring

See `docs/` for the wiring diagram and photos of the real setup.

- LDR left: 5V - LDR - A0 - 10k - GND
- LDR right: 5V - LDR - A1 - 10k - GND
- Thermistor: 5V - thermistor - A3 - 10k - GND
- Joystick: +5V -> 5V, GND -> GND, VRx -> A4
- Servo: signal -> D9, + -> 5V, - -> GND

## Process & reflection

My first idea was QuietZone, a noise monitor, but my kit didn't come with a
sound sensor, so I changed to Girasol, a solar tracker. You can see that switch
in the early commit history.

The biggest problem was that the panel always turned to one side and stayed
there, even with the same light on both sensors. I found out the two LDRs aren't
identical from the factory, so one always reads a bit higher than the other.
Since the code compares left vs right, it always thought one side was brighter. I
fixed it by measuring the difference between the two sensors at startup and
subtracting it, so the servo only reacts to a real change in the light. I also
had a bug where the manual angle slider moved the servo even in auto mode, which
I fixed on the Arduino side.

What I would do differently: start earlier. I began later than the suggested
plan and had less than three weeks, so the end was a bit rushed. Next time I'd
spread the work out more and test the hardware sooner.

## Sources and tools

- Arduino documentation (Servo library, analog input, serial)
- Node-RED and node-red-dashboard documentation
- AI assistant (Claude) - helped me plan the project and debug the Arduino
  code, and set up the Node-RED flow. I made sure I understand every part so I
  can explain and change it myself.