# Arduino Laser Communication Using Morse Code

I built this system for my bachelor's final project at the University of Guilan. I wanted to see how I could use a laser to send text from one Arduino to another.

![Project overview](images/system-overview.png)

## How it works

I used two Arduino Uno boards, one for sending data and the other for receiving it.

On the transmitter side, I used a piezoelectric sensor to enter Morse code. One tap represents a dot and two taps represent a dash. The Arduino then sends the code by turning the laser on and off.

On the receiver side, an LDR detects the laser pulses. Based on their duration, the Arduino identifies the dots and dashes, converts them into letters and displays the message in the Serial Monitor.

## Components

- 2 Arduino Uno boards
- Piezoelectric sensor
- Laser module
- LDR module (LM393)
- P2N2222A transistor
- Buzzer
- Resistors

## Hardware setup

### Transmitter

![Transmitter](images/transmitter.png)

### Receiver

![Receiver](images/receiver.png)

### Wiring diagram

![Wiring diagram](images/wiring-diagram.png)

## Code

I wrote both programs in C/C++ using the Arduino IDE.

- [Transmitter](transmitter/transmitter.ino)
- [Receiver](receiver/receiver.ino)

## Testing

I tested the system outdoors at 0.5, 1, 2, 3 and 3.5 meters. I repeated the tests at three different times of day because I wanted to see how sunlight affected the receiver.

Getting the timing right and adjusting the sensitivity of the light sensor were two of the main challenges I faced during this project.

![Outdoor testing](images/outdoor-testing.png)

### Test results

I tested the system at 12 PM, 5 PM and 9 PM to see how changes in ambient light affected the receiver.

| Distance | 12 PM | 5 PM | 9 PM |
| --- | --- | --- | --- |
| 0.5 m | Successful | Successful | Successful |
| 1 m | Successful | Successful | Successful |
| 2 m | Successful | Successful | Successful |
| 3 m | Successful after adjustment | Successful | Successful |
| 3.5 m | Successful after adjustment | Successful | Successful |

During the midday test, sunlight affected the light sensor at longer distances. I adjusted the sensor sensitivity, and the receiver was able to decode the signals correctly.

I did not need to make this adjustment during the evening and nighttime tests.

## Next step

The main limitation of this system is its transmission speed. I'm now working on another version using a Raspberry Pi and an Arduino.

This time, I'm sending data in binary instead of Morse code. My goal is to make the system faster and eventually use it to transfer files.
