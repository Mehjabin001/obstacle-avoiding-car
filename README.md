# Obstacle Avoiding Car Using Arduino Uno R3

A low-cost autonomous car that detects obstacles with a servo-mounted ultrasonic sensor and steers toward the clearer side.

Course project for EEE 4103 (Microprocessor and Embedded Systems), American International University-Bangladesh (AIUB).

![Angled view of the car](images/angled_view.jpg)

![Top view of the car](images/top_view.jpg)

## Components
- Arduino Uno R3
- HC-SR04 ultrasonic sensor
- SG90 servo motor
- L298N dual H-bridge motor driver
- 4 x DC gear motors with wheels and chassis
- 7.4 V pack (2 x 3.7 V 18650 Li-ion cells) with inline power switch

## Wiring
| Signal | Arduino pin |
|---|---|
| HC-SR04 TRIG | A1 |
| HC-SR04 ECHO | A2 |
| SG90 servo signal | D10 |
| Left motors forward / backward | D7 / D6 |
| Right motors forward / backward | D5 / D4 |

The four motors are wired as two parallel pairs (left and right). The battery feeds the L298N motor supply, and the module's onboard 5 V regulator powers the Arduino and sensor logic. All grounds are common.

### Simulation
The Tinkercad circuit uses a 9 V battery and a driver IC on a breadboard. The physical car uses a 7.4 V pack and an L298N module.

![Tinkercad circuit](images/tinkercad_circuit.jpg)

## How it works
1. Drive forward while the front distance is above 45 cm.
2. On an obstacle, stop, reverse briefly and stop again.
3. Sweep the servo right and left and measure each side.
4. Turn toward the side with more free space.

The main sketch also confirms an obstacle with a second reading and turns around when both sides are below 20 cm.

## Folders
- `obstacle_avoiding_car/` - revised sketch
- `original_version/` - earlier sketch. Its turn decision compares the front distance (not the right distance) with the left distance.

## Setup
1. Install the Arduino IDE.
2. In Library Manager, install **NewPing** (**Servo** is a standard library).
3. Open `obstacle_avoiding_car/obstacle_avoiding_car.ino`.
4. Select **Arduino Uno** and the correct port, then upload.

## Survey
A Google Forms survey with 46 respondents was part of the project.
- 55.6% preferred ultrasonic sensors for detection (45 answered)
- 52.2% would trust an obstacle-avoiding car, and 30.4% said maybe
- 58.7% considered BDT 3,000-5,000 a reasonable price

## Timeline
16 July 2026 to 14 August 2026.

## Future work
Bluetooth or Wi-Fi telemetry, GPS navigation and AI-based path planning.
