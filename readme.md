# Reef Monitoring Firmware 🌊

This project implements a **distributed firmware system** for real-time environmental monitoring.  
Each node collects **pH, Temperature, and UV** data, applies local filtering + risk detection, and transmits summaries to a coordinator node.

## Features

- Multi-sensor acquisition (polling + interrupt style ready)
- Fixed-point math (Q16.16) for MCU efficiency
- Three-stage **risk detection with hysteresis**
- Adaptive sampling to reduce power consumption
- Compact framing protocol for node → coordinator communication

## Tech Stack

- C++ (firmware-friendly, no dynamic allocation)
- Simulation harness for PC testing
