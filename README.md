# ESP32 BLE Scanner with RSSI Distance Estimation

## Overview

This project demonstrates how to use an ESP32 to scan for nearby Bluetooth Low Energy (BLE) devices and estimate their distance based on RSSI (Received Signal Strength Indicator).

The system continuously scans for BLE advertisements, prints device information to the serial monitor, and applies a path-loss model to approximate the distance to each detected device.

## Features

- BLE device scanning using ESP32
- Real-time RSSI readings
- Distance estimation using signal strength
- Serial output with device name, MAC address, and distance
- Configurable environmental parameters

## Hardware Requirements

- ESP32 development board (ESP32-WROOM-32E or compatible)
- USB cable for programming and power

## Software Requirements

- Arduino IDE
- ESP32 board support package
- BLE library (included with ESP32 Arduino core)

## Installation

1. Install the Arduino IDE.
2. Add ESP32 board support:
   - Open Arduino IDE
   - Go to File > Preferences
   - Add the ESP32 board manager URL
   - Install "esp32" from Board Manager
3. Connect your ESP32 board via USB.
4. Select the correct board and port.
5. Upload the code to the device.

## Usage

1. Open the Serial Monitor (baud rate: 115200).
2. Reset or power the ESP32.
3. Observe detected BLE devices and their estimated distances.

Each scan cycle prints:
- Device name (if available)
- MAC address
- RSSI (signal strength in dBm)
- Estimated distance in meters

## Distance Estimation Model

Distance is calculated using the logarithmic path-loss model:
