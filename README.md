ESP32 IR Object Counter with OLED Display

1. Project Overview

The ESP32 IR Object Counter with OLED Display is an embedded systems project that detects objects using an Infrared (IR) sensor and counts the detected objects.

The ESP32 microcontroller reads the digital output of the IR sensor, processes the detection signal, and updates the object count on a 0.96-inch OLED display.

An LED provides a visual indication whenever an object is detected.

This project is developed using Embedded C and the ESP-IDF framework.

2. Project Objectives

- Interface an IR sensor with the ESP32.
- Detect objects using a digital input signal.
- Implement object counting using Embedded C.
- Display the count on an OLED display.
- Control an LED based on object detection.
- Understand GPIO and I2C communication.
- Implement software debouncing.
- Gain practical experience with ESP-IDF.

3. Hardware Components

Component| Purpose
ESP32 DevKit C V4| Main microcontroller
HW-201 IR Obstacle Detection Sensor| Object detection
0.96-inch OLED Display (SSD1306, 128×64)| Displays object count
LED| Visual detection indication
220Ω Resistor| Limits LED current
Breadboard| Circuit prototyping
Jumper Wires| Electrical connections
USB Cable| Programming and power

4. Circuit Diagram

The following circuit diagram illustrates the connections between the ESP32, IR sensor, OLED display and LED.

"ESP32 IR Object Counter Circuit Diagram" (IR OBJECT COUNTER CIRCUIT DIAGRAM.jpeg)

Note: This is an illustrative wiring diagram. Verify the actual module pinouts and supply-voltage requirements before making hardware connections.

5. Pin Connections

IR Sensor to ESP32

IR Sensor Pin| ESP32 Pin
VCC| 3.3V, if supported by the module
GND| GND
OUT| GPIO 27

OLED Display to ESP32

OLED Pin| ESP32 Pin
VCC| 3.3V, if supported by the module
GND| GND
SDA| GPIO 21
SCL| GPIO 22

LED to ESP32

LED Connection| ESP32 Pin
Anode (+)| GPIO 19 through 220Ω resistor
Cathode (−)| GND

Important: All components must share a common ground. The ESP32 GPIO pins use 3.3V logic. Ensure the IR sensor output is safe for the ESP32.

6. Software Requirements

- Visual Studio Code
- ESP-IDF Extension
- ESP-IDF Framework
- Embedded C
- Git
- GitHub

7. System Working Principle

The system works as follows:

1. The IR sensor detects an object in front of it.
2. The sensor changes its digital output according to object detection.
3. The ESP32 reads the sensor output through GPIO 27.
4. The program checks the sensor signal and applies software debouncing.
5. When a valid detection is confirmed, the object count increases.
6. The LED connected to GPIO 19 turns ON during detection.
7. When the object is no longer detected, the LED turns OFF.
8. The OLED display shows the updated object count.

Sensor logic: The program assumes an active-LOW sensor output. A LOW signal represents object detection.

8. Project Features

- IR-based object detection.
- Automatic object counting.
- Real-time count display on OLED.
- LED indication during object detection.
- Software debouncing.
- ESP32 GPIO interfacing.
- I2C communication with OLED.
- ESP-IDF-based development.

9. Technical Implementation

9.1 GPIO Interfacing

GPIO stands for General Purpose Input/Output.

- GPIO 27 is configured as an input for the IR sensor.
- GPIO 19 is configured as an output for the LED.
- An internal pull-up configuration is used for the sensor input.

9.2 I2C Communication

I2C stands for Inter-Integrated Circuit.

It is a communication protocol that uses two signal lines:

- SDA – Serial Data
- SCL – Serial Clock

The OLED display communicates with the ESP32 using I2C at address "0x3C".

9.3 Software Debouncing

Sensor signals can fluctuate briefly during detection.

Software debouncing helps prevent unwanted repeated counts caused by unstable input signals.

A debounce interval of 60 milliseconds is used in this project.

9.4 FreeRTOS

FreeRTOS is a real-time operating system integrated into ESP-IDF.

The application uses "vTaskDelay()" to introduce a delay between sensor checks and avoid continuously polling the input without a pause.

10. Source Code

The main application source code is available in:

main/hello_world_main.c

The application is written in Embedded C using ESP-IDF APIs.

11. Project Demonstration Video

The following recorded video demonstrates the working behaviour of the ESP32 IR Object Counter project.

The video is a silent demonstration and does not include voice narration.

Demonstration highlights:

- IR sensor object detection.
- Object count displayed on the OLED screen.
- LED response during object detection.

Project Demonstration Video:

"Watch the ESP32 IR Object Counter Demonstration Video" (https://youtu.be/_jxKhquhB2U?si=ze9IyrRj-AkAL93C)

12. Expected Output

When an object is detected:

- The IR sensor output changes.
- The ESP32 reads the detection signal.
- The object count increases after valid detection.
- The LED turns ON.
- The OLED displays the updated count.

When the object is removed:

- The sensor returns to its normal state.
- The LED turns OFF.
- The displayed count remains available.

13. Applications

- Basic object counting systems.
- Entry and exit monitoring prototypes.
- Product counting on small conveyor systems.
- Automated monitoring systems.
- Embedded systems learning projects.

14. Future Improvements

- Add a second IR sensor for entry and exit counting.
- Add a reset button to clear the count.
- Store the object count in non-volatile memory.
- Add Wi-Fi connectivity for remote monitoring.
- Integrate MQTT for IoT-based monitoring.
- Develop an advanced industrial object-counting prototype.

15. Learning Outcomes

Through this project, I gained practical experience with:

- ESP32 microcontroller programming.
- Embedded C programming.
- ESP-IDF development environment.
- Digital sensor interfacing.
- GPIO configuration and control.
- I2C communication.
- OLED display interfacing.
- Software debouncing.
- FreeRTOS delay functions.
- Git and GitHub version control.

16. Project Structure

ESP32_IR_Object_Counter/
│
├── main/
│   ├── CMakeLists.txt
│   └── hello_world_main.c
│
├── .devcontainer/
├── .vscode/
├── .clangd
├── .gitignore
├── CMakeLists.txt
├── README.md
├── sdkconfig.ci
└── IR OBJECT COUNTER CIRCUIT DIAGRAM.jpeg

17. Author

Embedded Systems Project

Developed using ESP32 and ESP-IDF.

GitHub Repository:

"ESP32_IR_Object_Counter" (https://github.com/thadakaudayasree-afk/ESP32_IR_Object_Counter)
