# Footstep Energy Harvesting Using a Piezoelectric Disc, Arduino Uno & Supercapacitor

![Status](https://img.shields.io/badge/Status-Prototype%20Completed-green)
![Hardware](https://img.shields.io/badge/Platform-Arduino%20Uno-00979D)
![License](https://img.shields.io/badge/License-MIT-yellow)

A low-cost mini project from **KPR Institute of Engineering and Technology (KPRIET)** that converts mechanical energy from footsteps into stored electrical energy using piezoelectric discs, a Schottky bridge rectifier, and a supercapacitor—monitored in real time with an **Arduino Uno** and **I2C OLED display**.

---

## Preview

### OLED Display & Prototype Setup
![Footstep Generator Prototype](image%202.JPEG)

### Overhead Breadboard Layout
![Overhead Prototype View](<project image 1.JPEG>)

---

## Table of Contents
1. [Objective](#objective)
2. [Working Principle](#working-principle)
3. [Components Required](#components-required)
4. [Circuit Connections](#circuit-connections)
5. [Energy Analysis](#energy-analysis)
6. [How to Run](#how-to-run)
7. [Team Members](#team-members)
8. [Repository Files](#repository-files)
9. [License](#license)

---

## Objective

- Convert footstep pressure into electrical energy using brass-backed piezoelectric (PZT) discs.
- Rectify the AC pulse output into DC using a low-drop Schottky bridge rectifier and store it in a supercapacitor.
- Use an Arduino Uno to count footsteps, measure **voltage stored** and **voltage used**, and compute stored energy (`E = ½CV²`).
- Drive a low-current LED indicator from the stored charge to demonstrate usable output.

---

## Working Principle

1. **Piezoelectric Effect:** Pressing and releasing the disc deforms the PZT ceramic crystal, generating alternating voltage pulses.
2. **Full-Wave Rectification:** Four **1N5819 Schottky diodes** convert both press and release pulses to DC with a low forward voltage drop (~0.2–0.4 V).
3. **Energy Storage:** Each pulse charges the **supercapacitor** (`0.47 F` to `1 F`, `5.5 V` rated) incrementally.
4. **Monitoring & Display:**
   - Pin **`A0`** reads the **voltage stored** across the supercapacitor.
   - Pin **`A1`** detects piezo/step pulses for **footstep counting** (with 300 ms debounce).
   - Pin **`A2`** reads the **output / voltage used** at the load.
   - The Arduino calculates energy (`E = ½ × C × V²`) and updates the **OLED display** and **Serial Monitor**.

---

## Components Required

| Component | Specification | Qty | Role |
| :--- | :--- | :---: | :--- |
| Piezoelectric disc | 27 mm (or 35 mm) brass-backed PZT | 4–6 | Generates AC from footstep force |
| Arduino Uno | ATmega328P, 10-bit ADC, 5V logic | 1 | Voltage sensing, step counting, display |
| Supercapacitor | 0.47 F – 1 F, 5.5 V rated | 1 | Stores harvested energy |
| Rectifier diodes | 1N5819 Schottky (low forward drop) | 4 | Full-wave bridge rectifier |
| Resistors | 1 MΩ, 10 kΩ, 330 Ω | 1 each | Piezo load, ADC protection, LED limit |
| Zener diode | 5.1 V, 0.5 W | 1 | Clamps overvoltage spikes on analog pins |
| Display | 0.96" I2C OLED (SSD1306, 128×64) | 1 | Displays steps, stored V, used V, energy |
| LED | Low-current red LED | 1 | Visual indicator of stored energy |
| Breadboard & jumpers | 830-point board + male-to-male wires | 1 set | Solder-free prototyping |

---

## Circuit Connections

| From | To | Notes |
| :--- | :--- | :--- |
| Piezo disc wire 1 | Bridge AC input 1 | Multiple discs can be wired in parallel |
| Piezo disc wire 2 | Bridge AC input 2 | AC polarity does not matter |
| 1 MΩ resistor | Across piezo wires | Provides a discharge path for step sensing |
| Bridge DC (+) | Supercapacitor (+) | Observe polarity |
| Bridge DC (−) | Supercapacitor (−) & Arduino GND | Common ground is required |
| Supercapacitor (+) | Arduino `A0` via 10 kΩ | Stored voltage monitoring |
| 5.1 V Zener diode | Cathode to `A0`, Anode to GND | Protects ADC input from spikes |
| Piezo wire 1 | Arduino `A1` via 10 kΩ | Step detection (add second Zener here) |
| Load / Output node | Arduino `A2` via 10 kΩ | Voltage used / output monitoring |
| OLED (`VCC`, `GND`, `SDA`, `SCL`) | `5V`, `GND`, `A4`, `A5` | I2C address `0x3C` |
| Arduino `D8` | 330 Ω → LED anode (cathode to GND) | Turns ON when `V_stored > 2.5 V` |

> **Safety Note:** Unloaded piezo discs can spike above 10 V on a hard stomp. Always keep the **10 kΩ series resistors** and **5.1 V Zener clamps** in place, and never charge a 5.5 V supercapacitor above its rating or connect it to the Arduino `5V` pin.

---

## Energy Analysis

- **Single Disc Estimate:** A single 27 mm disc yields roughly **microjoules per step** after rectifier and impedance-matching losses.
- **Stored Energy Formula:** `E = ½ × C × V²`
  - `0.1 F` at `1 V` → `0.050 J` (~5,000 steps at 10 µJ/step)
  - `0.47 F` at `1 V` → `0.235 J` (~23,500 steps at 10 µJ/step)
  - `0.47 F` at `2 V` → `0.940 J` (~94,000 steps at 10 µJ/step)
  - `1.0 F` at `1 V` → `0.500 J` (~50,000 steps at 10 µJ/step)

This prototype demonstrates micro-energy harvesting for ultra-low-power loads (indicator LEDs, sensors) rather than replacing mains power.

---

## How to Run

1. Assemble the bridge rectifier, supercapacitor, Zener clamp, OLED, and LED on the breadboard as listed above.
2. Open `footstep_energy_harvester.ino` in the **Arduino IDE**.
3. Install **Adafruit SSD1306** and **Adafruit GFX Library**.
4. Select **Arduino Uno** and the correct COM port, then click **Upload**.
5. Open the **Serial Monitor** at **9600 baud** or view live readings directly on the OLED.
6. *(Optional)* Open `Dashboard for footsteps.html` in a browser to preview the web dashboard UI (designed for a live `/data` endpoint).

---

## Team Members

Department of Electronics and Communication Engineering (VLSI),  
**KPR Institute of Engineering and Technology (Autonomous), Coimbatore**

- **Eniiyan T** (`26EV017`)
- **Harish G** (`26EV018`)
- **Brahmos Paul Pandi T** (`26EC033`)
- **Sumesh V** (`26EC334`)
- **Mithun S** (`26EV027`)

*Guided by Dr. P. Anil Kumar*

---

## Repository Files

- `README.md` — Project documentation
- `footstep_energy_harvester.ino` — Arduino Uno code (OLED + Serial voltage stored/used & step counter)
- `Dashboard for footsteps.html` — Web dashboard interface for step activity & light control
- `Footstep_Energy_Harvesting_Project_Report.docx` — Full mini project report
- `image 2.jpeg` — Prototype photo with OLED readings
- `project image 1.jpeg` — Overhead breadboard setup photo
- `LICENSE` — MIT License

---

## License

This project is licensed under the [MIT License](LICENSE).
