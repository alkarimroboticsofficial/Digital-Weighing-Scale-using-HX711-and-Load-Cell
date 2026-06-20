# ⚖️ Digital Weighing Scale using ESP32, HX711 Load Cell Amplifier and OLED Display

An ESP32-based **Digital Weighing Scale** that measures weight using a **Load Cell** and **HX711 Load Cell Amplifier**. The measured weight is displayed in real-time on a **0.96-inch SSD1306 OLED Display** with high precision.

---

## 📌 Project Overview

This project demonstrates how to build a **digital weighing scale** using an ESP32 microcontroller. The load cell senses the applied weight, while the HX711 module amplifies and converts the sensor signal into digital data that the ESP32 can process.

The system continuously measures the weight and displays it on an OLED display in **kilograms (kg)**.

Features include:

- Real-time weight measurement
- Automatic tare during startup
- Stable readings using averaging
- OLED graphical display
- Serial Monitor output for debugging

---

## 🖼️ Circuit Diagram

![Circuit Diagram](circuit_diagram.png)

---

# 🛠️ Components Used

| Component | Quantity |
| ---------- | -------- |
| ESP32 Development Board | 1 |
| HX711 Load Cell Amplifier | 1 |
| Load Cell (1kg / 5kg / 10kg) | 1 |
| 0.96" SSD1306 OLED Display (I2C) | 1 |
| Jumper Wires | As Required |
| USB Cable | 1 |

---

# ⚙️ Working Principle

1. The Load Cell detects the applied weight.
2. The HX711 amplifier converts the tiny analog signal into digital data.
3. ESP32 reads the digital data from HX711.
4. During startup, the scale automatically performs a tare operation.
5. The measured weight is converted into kilograms.
6. Small fluctuations around zero are filtered.
7. The weight is displayed on the OLED screen.
8. The same value is also printed on the Serial Monitor.

---

# 🔌 Pin Connections

## HX711 Load Cell Amplifier

| HX711 Pin | ESP32 Pin |
| ---------- | --------- |
| VCC | 3.3V |
| GND | GND |
| DT (DOUT) | GPIO12 |
| SCK | GPIO13 |

---

## SSD1306 OLED Display

| OLED Pin | ESP32 Pin |
| -------- | --------- |
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO20 |
| SCL | GPIO21 |

---

## Load Cell to HX711

| Load Cell Wire | HX711 Pin |
| -------------- | --------- |
| Red | E+ |
| Black | E- |
| White | A- |
| Green | A+ |

> **Note:** Some load cells may have different wire colors. Check your load cell datasheet before connecting.

---

# 💻 Features

- Real-time weight measurement
- Automatic tare calibration
- OLED graphical display
- Weight displayed in kilograms
- Stable readings using averaging
- Micro fluctuation filtering
- Serial Monitor debugging
- Compact and low-cost design

---

# 🧠 ESP32 Code Logic

The ESP32 performs the following tasks:

- Initializes the OLED display
- Initializes the HX711 module
- Performs automatic tare during startup
- Reads multiple samples from HX711
- Calculates average weight
- Converts grams into kilograms
- Removes negative values using `abs()`
- Filters very small values close to zero
- Displays weight on OLED
- Sends readings to Serial Monitor

---

# 📊 Weight Measurement Formula

The measured value is converted into kilograms using:

```text
Weight (kg) = Weight (grams) ÷ 1000
```

To remove negative readings:

```text
Weight = abs(Weight)
```

To ignore tiny fluctuations:

```text
If Weight < 0.005 kg

Display = 0.000 kg
```

---

# 🚀 Installation Steps

1. Connect the Load Cell to the HX711 module.
2. Connect the HX711 module to the ESP32.
3. Connect the OLED display using I2C.
4. Install the required libraries.
5. Upload the code to the ESP32.
6. Keep the weighing platform empty during startup.
7. Wait until the OLED displays **Scale Ready!**
8. Place an object on the load cell.
9. The measured weight will appear on the OLED display.

---

# 📚 Required Libraries

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "HX711.h"
```

Install the following libraries from Arduino Library Manager:

- Adafruit GFX Library
- Adafruit SSD1306
- HX711 by Bogde

---

# 🔧 Calibration

The load cell requires calibration for accurate weight measurement.

Current calibration factor:

```cpp
const float CALIBRATION_FACTOR = 420.0;
```

If the displayed weight is incorrect:

- Increase the calibration factor if the displayed weight is lower than the actual weight.
- Decrease the calibration factor if the displayed weight is higher than the actual weight.

Adjust the calibration factor until the measured weight matches a known reference weight.

---

# 🔮 Future Improvements

- Bluetooth weight monitoring
- Wi-Fi data logging using ESP32
- Mobile application support
- Battery-powered operation
- Automatic calibration
- Weight history storage
- IoT cloud integration
- Buzzer overload warning

---

# 🎯 Applications

- Kitchen weighing scale
- Grocery weighing machine
- Industrial weight monitoring
- Smart inventory systems
- Laboratory measurements
- Educational embedded systems projects
- IoT-based weighing systems

---

# 👨‍💻 Author

**Muhammad Zulqarnain**  
BS Intelligent Systems & Robotics

---

# 📄 License

This project is open-source and free to use for educational purposes.
