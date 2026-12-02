# Girasol - Solar Tracker

Computer Toolkit - semester assignment
Author: Adrián Rubén Alonso Jiménez
Tier: 2
Deadline: 13/12 - Defense: 14/12

## Concept

I built Girasol, a small solar tracker that works like a sunflower. Two light
sensors (LDRs), one on each side of a small panel, tell the Arduino which side
is brighter, and a servo turns the panel toward the light so it always faces
the strongest source. 

A thermistor measures the panel's temperature. The idea
is to show, in a simple object, how a solar panel captures more light when it
follows the light instead of staying fixed. On the dashboard you can see the
live light levels, the panel angle and the temperature, plus more useful things
than the raw numbers: the average light, how much of the time the panel stayed
well aligned, how much it had to move, and when the brightest moment was. You
can switch between automatic and manual mode, move the panel yourself, and set a
low-light alarm from the dashboard or with an IR remote.

## Tier

I am going for Tier 2. This is my checklist.

Tier 2 (on top of Tier 1):
- [ ] 3 input components, with 1 we did not use in class: two LDRs, a thermistor and an IR remote (IR is the new one)
- [ ] At least 2 dashboard controls that change the Arduino: auto/manual mode, manual angle slider, low-light threshold
- [ ] Thresholds can be changed from the dashboard, not fixed in the code
- [ ] Richer statistics (see below) and a reset button
- [ ] Dashboard split over 2+ pages: Live, Statistics, Settings
- [ ] My own HTML/CSS in a template node for the panel widget

Tier 1:
- [ ] Clear concept (who, what, why)
- [ ] 2 different sensors: LDR (light) and thermistor (temperature)
- [ ] An output that reacts to the data: servo (+ RGB and LCD)
- [ ] Arduino sends data over serial
- [ ] Node-RED checks the messages and ignores broken ones
- [ ] Dashboard shows each sensor live, with a chart and a gauge
- [ ] 2 live statistics (min, max, average over the last N readings)
- [ ] 1 threshold alert (colour change or notification)
- [ ] For one analog sensor I show the raw value (0-1023) next to the converted value and explain the conversion
- [ ] Code split into functions and commented

## Live statistics

These are the statistics I calculate and why they are useful:

- Moving average of the light level (last N readings): the real light, without one shadow throwing it off.
- Percentage of time the panel stayed well aligned: how good the tracking was.
- How much the panel moved (number of adjustments): how hard it had to work.
- Brightest moment, with the time it happened.
- A trend arrow (light going up, down or stable).
- Average and maximum panel temperature.

## How to run

(I will fill this in once it is working.)

- Arduino libraries:
- COM port:
- Node-RED nodes to install:
- Steps:

## Process & reflection

(To write at the end, max 1 page.)

- Plan vs what actually happened:
- Biggest problem and how I solved it:
- What I would do differently:
- Sources and tools I used:

## Sources & tools used

- Arduino Language Reference: https://www.arduino.cc/reference/en/
- Node-RED documentation: https://nodered.org/docs/
- ELEGOO UNO R3 kit tutorials
- AI assistant (Claude), for learning and debugging. Everything I submit I can explain myself.
