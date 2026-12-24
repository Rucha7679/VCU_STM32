# CAN-Based EV Supervisory Vehicle Control Unit (VCU)

## Project Overview

This project implements a CAN-based supervisory Vehicle Control Unit (VCU) for an Electric Vehicle (EV) using the **STM32F407 microcontroller**.

The system simulates the communication and coordination between four major EV subsystems:

- **Vehicle Control Unit (VCU):** Supervises vehicle operation and coordinates subsystem communication.
- **Battery Management System (BMS):** Simulates battery parameters such as voltage, current, and temperature.
- **Inverter:** Simulates motor-related parameters and operating status.
- **Charger:** Simulates charging parameters and charging status.

The subsystems exchange control and status information using the Controller Area Network (CAN) protocol. An OLED display provides real-time visualization of the simulated vehicle parameters.

## System Architecture

The VCU acts as the central supervisory controller, receiving simulated subsystem data and managing vehicle operating states.

**Communication flow:**

BMS ↔ VCU  
Inverter ↔ VCU  
Charger ↔ VCU  

The system uses CAN message identifiers to distinguish between messages belonging to different subsystems.

## Hardware Components

| Component | Purpose |
|---|---|
| STM32F407 | Main controller / VCU |
| OLED Display | Displays vehicle and subsystem parameters |
| CAN Peripheral | CAN communication |
| STM32 Development Board | Firmware execution and testing |

## Software and Tools

- Embedded C
- STM32CubeIDE
- STM32 HAL Libraries
- STM32 CAN Peripheral (bxCAN)
- CAN Protocol
- I2C OLED Interface

## Key Features

- CAN-based communication between simulated EV subsystems.
- Simulation of BMS, inverter, and charger parameters.
- Centralized vehicle supervision through the VCU.
- OLED-based visualization of subsystem readings.
- CAN message transmission and reception using configured message identifiers.
- Vehicle operating-state management.

## CAN Communication Implementation

The STM32F407's CAN peripheral was configured to implement CAN message transmission and reception.

During development and testing, the **CAN Loopback Mode** was used to validate the CAN communication functionality internally without requiring an external CAN bus connection.

This allowed testing of:
- CAN message transmission.
- CAN message reception.
- Message identifier handling.
- Data-frame processing.
- Communication logic within the VCU firmware.

## OLED Display

An OLED display was integrated to visualize the simulated subsystem readings and vehicle status.

The display provides a convenient interface for monitoring the system during execution.

## Project Objectives

1. Understand CAN protocol implementation in STM32 microcontrollers.
2. Develop modular firmware for EV subsystem simulation.
3. Implement centralized vehicle supervision.
4. Understand CAN message transmission and reception.
5. Integrate an OLED display for real-time monitoring.

## Future Improvements

- Implement communication between physically separate STM32 nodes.
- Integrate CAN transceivers for external CAN bus communication.
- Replace simulated subsystem values with actual sensor readings.
- Implement fault detection and diagnostic mechanisms.
- Extend the system with FreeRTOS-based task management.

## Project Status

Developed as an academic embedded systems project to explore CAN communication and EV supervisory control architecture.
