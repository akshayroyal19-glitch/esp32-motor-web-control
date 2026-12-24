# ESP32 Motor Web Control

Control the speed and direction of a DC gear motor from your phone browser. No internet or app needed.

## Parts
ESP32, L298N driver, DC gear motor, motor battery, jumper wires.

## Wiring
| ESP32 | L298N |
|---|---|
| GPIO 25 | ENA (remove the ENA jumper) |
| GPIO 26 | IN1 |
| GPIO 27 | IN2 |
| GND | GND (also join battery negative) |

Motor goes to OUT1 and OUT2. Battery positive goes to the 12V terminal.

## Run
1. Install ESP32 board package 3.x in Arduino IDE.
2. Open `motor_control/motor_control.ino`, change the Wi-Fi password, and upload.
3. Join the `ESP32-Motor` Wi-Fi on your phone.
4. Open http://192.168.4.1

The motor stops when no phone is connected.
