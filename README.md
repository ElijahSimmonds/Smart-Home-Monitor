# Smart Home Monitor

An Arduino Uno room monitor that shows date, time, temperature, humidity and air quality on a 16x2 LCD, with LED and buzzer alerts.
 
## Demo
![My Smart Home Monitor](images/demo.jpeg)

[Watch the video](https://www.youtube.com/watch?v=EfMme26Me_o&authuser=1)

## Features
- Home screen with day, date and 24-hour time
- Rotating temperature/humidity and air quality display
- Green, yellow and red status LEDs with buzzer alerts
- 5-minute MQ135 warm-up to avoid false readings
- Three-button menu: set clock, toggle alarms, check sensors, play Jingle Bells

## Parts
Arduino Uno, 16x2 LCD (no I2C backpack), contrast potentiometer, DHT11 module, MQ135, DS1307 RTC, buzzer, 3 LEDs, 3 push buttons, resistors, breadboard, male-to-male and male-to-female jumper wires 

## Wiring
| Part | Arduino pin |
|---|---|
| LCD RS, E, D4, D5, D6, D7 | 2, 3, 4, 5, 6, 7 |
| Buttons UP, SELECT, DOWN (other side to GND) | 8, 10, 12 |
| Buzzer | 9 |
| DHT11 data | 13 |
| MQ135 analog out | A0 |
| LEDs green, yellow, red (220 ohm each) | A1, A2, A3 |
| RTC SDA, SCL | A4, A5 |

LCD: VDD to 5V, VSS and RW to GND, V0 to the potentiometer's middle pin, backlight A to 5V through 220 ohm, K to GND.

## Setup
1. In the Arduino IDE Library Manager, install **RTClib**, **DHT sensor library** (and its Adafruit Unified Sensor dependency) and **LiquidCrystal**.
2. Upload `hardware_test/hardware_test.ino` to check the wiring.
3. Upload `smart_home_monitor/smart_home_monitor.ino`.

## Alert levels
| Type | Yellow | Red |
|---|---|---|
| Temperature | 80 F | 85 F |
| MQ135 raw reading | 370 | 470 |

## Limitations
The MQ135 values are uncalibrated raw readings. This is a learning project, not a smoke, gas or carbon monoxide alarm.

## How it works
The Arduino uses the DHT11 to measure temperature and humidity, and the MQ135 to pick up gases in the air. The LEDs react to the conditions in your room, and if the air quality or temperature reaches a certain threshold, the red LED comes on and the buzzer sounds an alarm.

## What I learned
I learned how to wire an LCD screen, MQ135, DHT11 and real-time clock (RTC). I also learned how the Arduino gets data from each module, how the 5V and ground rails on a breadboard work, and how current flows through my project.

One problem I solved was that my LCD screen turned on but didn't display any text. I learned that the wiring has to match the pin order in the code (pins 2 through 7 in my project), and that the potentiometer, which controls the screen's contrast, has to be adjusted properly.

## AI assistance
I built and tested the hardware and decided how it should work. Much of the code was written with AI assistance.
