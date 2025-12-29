# Data Driven Vehicle using CAN Protocol (LPC2129)

This project implements a **Data Driven Vehicle simulation** on the **LPC2129 Microcontroller** using the **CAN (Controller Area Network) Protocol**. It simulates vehicle parameters such as RPM, Speed, and Engine Load, and broadcasts this data over the CAN bus.

## 📌 Project Overview
The application consists of a simulated ECU (Electronic Control Unit) that:
1.  Generates synthetic sensor data.
2.  Packs this data into CAN frames.
3.  Transmits the frames via **CAN Controller 1** (CAN1).

## 🛠 Hardware Requirements
*   **Microcontroller**: NXP LPC2129 (ARM7TDMI-S)
*   **CAN Transceiver**: MCP2551 (or compatible 3.3V/5V transceiver) attached to CAN1 pins.
*   **Debug/Flash Tool**: Keil uVision / Flash Magic.

## 🔌 Pin Configuration (CAN1)
| Signal | Pin Name | Port Pin |
| :--- | :--- | :--- |
| **CAN1 RX** (Receive) | RD1 | **P0.23** |
| **CAN1 TX** (Transmit) | TD1 | **P0.24** |

## 📂 File Structure
*   **`main.c`**: Contains the main simulation loop. It updates vehicle parameters and calls the CAN driver to transmit data.
*   **`can.c`**: The CAN driver implementation. Handles initialization, message transmission, and reception using direct register access.
*   **`can.h`**: Header file containing LPC2129 register definitions and function prototypes.

## 📡 CAN Data Format
The system broadcasts a single CAN message with the following structure:
*   **Message ID**: `0x100` (Standard 11-bit)
*   **Baud Rate**: 250 kbps (Configurable in `can.c`, `C1BTR`)
*   **DLC**: 8 Bytes

**Payload Structure:**
| Byte 7 | Byte 6 | Byte 5 | Byte 4 | Byte 3 | Byte 2 | Byte 1 | Byte 0 |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 0x00 | 0x00 | 0x00 | 0x00 | **Engine Load** (8-bit) | **Speed** (8-bit) | **RPM High** | **RPM Low** |

## 🚀 How to Build and Run
1.  **Open Keil uVision**.
2.  Create a **New Project** and select **NXP LPC2129** as the target device.
3.  Right-click "Source Group 1" and select "Add Existing Files to Group".
4.  Add **`main.c`** and **`can.c`**.
5.  Go to **Project Options** -> **Output** and check "Create HEX File".
6.  **Build** the project (F7).
7.  **Flash** the generated `.hex` file to your LPC2129 board or load it into a simulator like **Proteus**.
