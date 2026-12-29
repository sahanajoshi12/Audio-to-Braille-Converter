# Audio-to-Braille Converter

## Project Overview
Developed an Arduino-based electromechanical Braille display system that converts received text messages into physical six-dot Braille patterns. The system uses Bluetooth communication and servo motor actuation to provide tactile output for visually impaired individuals.

## Key Features
- **Bluetooth Communication:** Receives text input through Bluetooth using Arduino serial communication.
- **Six-Dot Braille Display:** Converts alphabetic characters (A–Z) into corresponding six-dot Braille patterns.
- **Servo Motor Control:** Controls six servo motors using the PCA9685 PWM Servo Driver.
- **IR Sensor Integration:** Detects hand presence before displaying Braille characters.
- **Buzzer Feedback:** Provides audio alerts during system operation.

## Components Used
- Arduino
- PCA9685 16-Channel PWM Servo Driver
- 6 Servo Motors
- Bluetooth Module
- IR Sensor
- Buzzer

## Technologies Used
- Embedded C/C++
- Arduino IDE
- I2C Communication
- PWM Servo Control
- Bluetooth Serial Communication

## Working Principle
1. Text input is transmitted to the Arduino through Bluetooth.
2. The Arduino receives the message through serial communication.
3. Each alphabetic character is mapped to its corresponding six-dot Braille pattern.
4. The PCA9685 driver controls six servo motors to generate the required physical dot arrangement.
5. An IR sensor detects hand presence before displaying each character.
6. A buzzer provides feedback during operation.

## Achievement
🏆 **First Prize – Intercollege exhibition**

## Applications
- Assistive technology for visually impaired individuals.
- Tactile communication systems.
- Accessible learning solutions.

## Repository Structure

| Folder/File | Description |
|---|---|
| `audio_to_braille_converter.ino` | Arduino source code |
| `images/` | Hardware prototype photographs |
| `Circuit_Diagram/` | Circuit diagrams and connections |
| `3D_Models/` | Mechanical design and 3D models |
| `Flowchart/` | System workflow and flowchart |

## Hardware Implementation

The prototype integrates six servo motors controlled through a PCA9685 PWM driver to generate tactile Braille patterns. Bluetooth serial communication is used to receive text input, while an IR sensor and buzzer provide additional interaction and feedback.

## Project Achievement

🏆 First Prize – Intercollege Hackathon

## Technologies Used

- Arduino / Embedded C++
- Bluetooth Serial Communication
- I2C Communication
- PCA9685 PWM Servo Driver
- Servo Motor Control
- IR Sensor Interfacing
- Electromechanical Design

## Project Gallery

![Final Prototype](images/final_prototype.jpeg)

![Input Unit](images/input_unit.jpeg)

![Output Unit](images/output_unit.jpeg)

![Indication Unit](images/indication_unit.jpeg)

