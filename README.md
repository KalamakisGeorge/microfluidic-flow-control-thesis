# Microfluidic Flow Control Device via Additive Manufacturing & 3D Printing

**MSc Thesis — Department of Electrical & Electronic Engineering, University of West Attica (Athens, Greece)**  
**Author:** [George Kalamakis](https://www.linkedin.com/in/george-kalamakis/)

## Overview
This repository contains the embedded firmware developed for my Master's thesis on closed-loop microfluidic flow regulation in 3D-printed microfluidic channels. The firmware runs on an **ESP32** microcontroller (Arduino framework) and implements real-time sensor filtering, voltage divider scaling, anti-windup **PID control**, **PWM proportional valve actuation**, and high-speed CSV serial telemetry.

## System Architecture & Control Pipeline
1. **Sensor Acquisition & Signal Conditioning:**
   - Reads analog flow sensor signals via a 12-bit ADC (`GPIO 34`) through a resistive voltage divider (`R1 = 9.1 kΩ`, `R2 = 6.8 kΩ`, `R_int = 1.0 kΩ`).
   - Applies a **10-sample moving average filter** to suppress high-frequency fluidic and electrical noise before converting voltage to flow rate units.
2. **Closed-Loop PID Controller (`100 Hz` / `10 ms` sample time):**
   - Computes real-time proportional (`Kp = 2.5`), integral (`Ki = 0.8`), and derivative (`Kd = 0.1`) control terms against the target flow setpoint (`150.0`).
   - Includes **integral anti-windup clamping** (`0.0` to `500.0`) to prevent overshoot during startup or rapid setpoint changes.
3. **Actuation:**
   - Drives a proportional control valve via a 10-bit, `1 kHz` **LEDC PWM** signal (`GPIO 25`, duty cycle `0–1023`) while managing pump enable control (`GPIO 26`).
4. **Real-Time Telemetry:**
   - Streams comma-separated values (`timestamp, iTerm, setpoint, rawADC, currentFlow, outputPWM`) over UART (`115200 baud`) for live plotting and post-processing.

## Repository Contents
- `microfluidic_pid_controller.cpp` — Main ESP32 embedded C++ firmware implementing the moving-average ADC filter, PID loop, PWM valve control, and CSV serial logger.

## Technologies & Hardware
- **Language / Framework:** Embedded C++ (`Arduino.h` / ESP32 LEDC peripheral API)
- **Microcontroller:** ESP32
- **Control & Signal Processing:** Closed-Loop PID with Anti-Windup, Moving Average Digital Filtering, PWM Actuation, UART Serial Telemetry

## Experimental Validation Results
Evaluated in laboratory closed-loop step-response benchmarks (SMC PFMV505-1 MEMS flow sensor, SMC PVQ13 proportional valve, Thomas 20020307 micro-pump, LabVIEW & Keithley 2612 acquisition):

- **Calibration Accuracy (Max Deviation):** `< 0.6%`
- **Rise Time ($t_r$):** `120 ms`
- **Settling Time ($t_s$):** `310 ms`
- **Maximum Overshoot:** `4.2%`
- **Repeatability ($\sigma$):** `± 0.85 mL/min`

