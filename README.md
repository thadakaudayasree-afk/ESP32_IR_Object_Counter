# ESP32 IR Object Counter using ESP-IDF

## 📌 Project Overview

The ESP32 IR Object Counter is an embedded systems project developed using the ESP32 microcontroller and ESP-IDF framework.

The project uses an Infrared (IR) sensor to detect objects and counts the number of detected objects. The count is displayed on an OLED display.

An LED is also used as a visual indicator during object detection.

This project demonstrates the practical implementation of GPIO interfacing, sensor interfacing, I2C communication, and embedded C programming using ESP-IDF.

## 🎯 Objectives

- Understand ESP32 GPIO configuration.
- Interface an IR sensor with ESP32.
- Implement object detection using an IR sensor.
- Display the object count on an OLED display.
- Understand I2C communication.
- Implement embedded programming using ESP-IDF.
- Gain practical experience with ESP32 hardware interfacing.

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit | Main microcontroller |
| IR Sensor | Detects objects |
| OLED Display (I2C) | Displays object count |
| LED | Visual detection indicator |
| 220Ω Resistor | Limits LED current |
| Breadboard | Circuit connections |
| Jumper Wires | Electrical connections |
| USB Cable | Programming and power |

## 💻 Software Requirements

- Visual Studio Code
- ESP-IDF Extension
- ESP-IDF Framework
- Embedded C
- Git and GitHub

## 🔌 Pin Connections

### IR Sensor to ESP32

| IR Sensor | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| OUT | GPIO 27 |

### OLED Display to ESP32

| OLED Pin | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

### LED to ESP32

| LED Connection | ESP32 |
|---|---|
| Anode (+) | GPIO 19 through 220Ω resistor |
| Cathode (-) | GND |

**Note:** All components share a common ground. Verify the IR sensor's voltage requirements before powering it.

## ⚙️ Working Principle

1. The IR sensor detects an object using infrared light.
2. When an object is detected, the sensor generates a digital output signal.
3. The ESP32 reads the sensor output through GPIO 27.
4. The object count is updated based on the detection.
5. The OLED display shows the updated object count.
6. The LED provides a visual indication during detection.

## 🧠 Concepts Used

- ESP32 GPIO
- Digital Input and Output
- IR Sensor Interfacing
- I2C Communication
- OLED Display Interfacing
- Embedded C Programming
- ESP-IDF Framework
- Microcontroller and Peripheral Interfacing

## 🔧 Development Environment

The project was developed using ESP-IDF in Visual Studio Code.

The ESP32 was programmed using the ESP-IDF build, flash, and monitor workflow.

## ▶️ Build, Flash and Monitor

The following ESP-IDF commands can be used from the project directory:

**Build the project:**

```bash
idf.py build
```

**Flash the firmware:**

```bash
idf.py -p COM3 flash
```

**Start serial monitor:**

```bash
idf.py -p COM3 monitor
```

Replace COM3 with the actual ESP32 serial port if it is different.

To exit the monitor, press `Ctrl + ]`.

## 📸 Project Demonstration

The following recorded video demonstrates the project and its working behaviour.

**Project Demonstration Video:**

[https://youtu.be/_jxKhquhB2U?si=ze9IyrRj-AkAL93C]

## 📂 Repository Structure

```text
ESP32_IR_Object_Counter/
│
├── main/
│   └── main.c
│
├── CMakeLists.txt
├── sdkconfig
├── README.md
└── .gitignore
```

*Note: The structure above represents the main ESP-IDF project files. Keep your actual project structure if it contains additional source files or component folders.*

## 🚀 Applications

- Object detection systems
- Basic production-line counting
- Entry and exit counting systems
- Smart automation projects
- Embedded monitoring systems

## 📚 Learning Outcomes

Through this project, I gained practical experience in:

- Working with ESP32 microcontrollers.
- Interfacing digital sensors.
- Configuring GPIO pins.
- Understanding I2C communication.
- Displaying sensor information on an OLED.
- Developing and flashing firmware using ESP-IDF.
- Debugging embedded hardware and software.

## 👩‍💻 Author

**Udayasree**

B.Tech – Electronics and Communication Engineering (ECE)

GitHub: [thadakaudayasree-afk](https://github.com/thadakaudayasree-afk)

---

⭐ If you find this project interesting, feel free to explore the repository!
