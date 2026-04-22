<div align="center">

# 🏠 Arduino Smart Hub

**An Arduino-based smart home automation system integrating multiple sensors and actuators for real-time environmental monitoring, security alerts, and automated door control.**

[![Arduino](https://img.shields.io/badge/Platform-Arduino%20Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Wokwi](https://img.shields.io/badge/Simulated%20on-Wokwi-4B0082?style=for-the-badge)](https://wokwi.com/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](./LICENSE)
[![Language](https://img.shields.io/badge/Language-C%2FC++-blue?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)

</div>

---

## 📸 Circuit Diagram

<div align="center">

![Circuit Diagram](media/circuit_diagram.png)

</div>

## 🎬 Demo Video

<div align="center">

[![Watch Demo](https://img.shields.io/badge/▶_Watch_Demo_Video-Click_Here-red?style=for-the-badge&logo=youtube&logoColor=white)](https://github.com/ak8x6/Arduino-Smart-Hub/releases/download/v1.0/demo_video.mp4)

> 📹 *Click the button above to download and watch the full project demonstration video.*

</div>

---

## 🧩 Overview

Smart Hub is a real-time Arduino-based home automation prototype that demonstrates the integration of **4 input sensors** and **4 output actuators** communicating over **digital, analog, I2C, and PWM** interfaces. The system performs:

- **Environmental Monitoring** — Continuously reads temperature and humidity via DHT22
- **Adaptive Lighting** — Automatically activates an LED in low-light conditions using an LDR
- **Security System** — Detects motion via PIR sensor and triggers an audible buzzer alarm
- **Automated Door Control** — Button-triggered servo-driven door with non-blocking auto-close logic

---

## ⚙️ Hardware Components

### Inputs (Sensors)

| Component | Interface | Pin | Function |
|---|---|---|---|
| **DHT22** | Digital (1-Wire) | `D2` | Temperature & humidity sensing |
| **PIR Motion Sensor** | Digital | `D3` | Intrusion / motion detection |
| **Push Button** | Digital (Pull-up) | `D4` | Manual door open trigger |
| **LDR Photoresistor** | Analog | `A0` | Ambient light level detection |

### Outputs (Actuators)

| Component | Interface | Pin | Function |
|---|---|---|---|
| **16×2 I2C LCD** | I2C (SDA/SCL) | `A4/A5` | Real-time data display |
| **SG90 Servo Motor** | PWM | `D9` | Automated door open/close |
| **Piezo Buzzer** | Digital | `D7` | Motion alarm alert |
| **Red LED** | Digital | `D8` | Automatic night light |

---

## 🔌 Wiring Diagram

```
Arduino Uno
├── D2  ──────── DHT22 (SDA)
├── D3  ──────── PIR Sensor (OUT)
├── D4  ──────── Push Button → GND
├── D7  ──────── Buzzer (+)
├── D8  ──────── LED (Anode) → 220Ω Resistor → GND
├── D9  ──────── Servo (PWM Signal)
├── A0  ──────── LDR Module (AO)
├── A4  ──────── LCD (SDA)   ── I2C Bus
├── A5  ──────── LCD (SCL)   ── I2C Bus
├── 5V  ──────── VCC (all modules)
└── GND ──────── GND (all modules)
```

---

## 🧠 System Logic

```
┌─────────────────────────────────────────────────────┐
│                    MAIN LOOP                         │
├─────────────────────────────────────────────────────┤
│                                                     │
│  ┌─── Read DHT22 ──→ Display Temp on LCD Row 0     │
│  │                                                  │
│  ├─── Read LDR ────→ Light < threshold? → LED ON   │
│  │                    Light ≥ threshold? → LED OFF  │
│  │                                                  │
│  ├─── Read PIR ────→ Motion? → Buzzer ON            │
│  │                    │        LCD: "MOTION!"       │
│  │                    │                             │
│  │                    No motion? → Buzzer OFF       │
│  │                                 LCD: Humidity    │
│  │                                                  │
│  └─── Read Button ─→ Pressed & door closed?         │
│                       → Servo 90° (open)            │
│                       → After 3s → Servo 0° (close) │
│                       (non-blocking via millis())   │
│                                                     │
│  delay(100ms) ─── Loop repeats ───────────────────  │
└─────────────────────────────────────────────────────┘
```

---

## 🔑 Key Implementation Details

### Non-Blocking Door Control
The servo door mechanism uses `millis()` instead of `delay()` for timing, allowing the rest of the system (sensors, LCD, buzzer) to continue operating while the door auto-closes after 3 seconds. This demonstrates understanding of **non-blocking embedded programming patterns**.

### Defensive Sensor Reads
All DHT22 readings are guarded with `isnan()` checks, gracefully displaying `"Error"` on the LCD instead of crashing or showing garbage data if the sensor fails.

### INPUT_PULLUP Button Design
The push button uses Arduino's internal pull-up resistor (`INPUT_PULLUP`), eliminating the need for an external resistor and demonstrating efficient hardware design.

---

## 🚀 How to Simulate

1. Visit [**Wokwi Simulator**](https://wokwi.com/)
2. Create a new **Arduino Uno** project
3. Copy `src/sketch.ino` into the code editor
4. Replace the default `diagram.json` with `simulation/diagram.json`
5. Add the libraries listed in `simulation/libraries.txt`
6. Click ▶️ **Start Simulation**

> 📎 **Direct Link:** [Open in Wokwi](https://wokwi.com/projects/463540059493599233)

---

## 📁 Project Structure

```
Arduino-Smart-Hub/
├── src/
│   └── sketch.ino              # Main Arduino source code
├── simulation/
│   ├── diagram.json            # Wokwi circuit diagram
│   └── libraries.txt           # Required library dependencies
├── media/
│   └── circuit_diagram.png     # Circuit wiring screenshot
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🛠️ Tech Stack

| Layer | Technology |
|---|---|
| **Microcontroller** | ATmega328P (Arduino Uno) |
| **Language** | C/C++ (Arduino Framework) |
| **Simulation** | Wokwi Web Simulator |
| **Communication** | I2C, Digital I/O, Analog, PWM |
| **Libraries** | `Wire.h`, `LiquidCrystal_I2C`, `DHT`, `Servo` |

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](./LICENSE) file for details.

---

