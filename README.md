# BME280 I2C Environmental Monitoring System (STM32F446RE)

**Status:** Completed and hardware-tested  
**Platform:** STM32F446RE (Nucleo)  
**Architecture:** I2C sensor interface + timer-driven sampling + interrupt-based UART output

---

## What It Does

A complete embedded environmental sensing system built on STM32 using the **BME280 sensor over I2C**.

The firmware periodically acquires environmental data, applies factory calibration compensation algorithms, and outputs real-world readings for:

- Temperature (°C)
- Pressure (hPa)
- Humidity (%RH)

The project was designed to move beyond simple peripheral usage and build a **real sensor-integrated embedded system** with clean firmware structure and hardware-validated outputs.

---

## System Architecture

The system operates using a structured acquisition pipeline:

```text
TIM2 Periodic Interrupt
        ↓
 ISR sets sample flag
        ↓
Main Loop Reads Sensor
        ↓
I2C Register Transactions
        ↓
Raw ADC Data Acquisition
        ↓
Calibration Compensation
        ↓
UART Interrupt Output
```

This design keeps interrupts lightweight while the main loop performs sensor processing.

---

## Hardware Used

- **MCU:** STM32F446RE (Nucleo)
- **Sensor:** BME280
- **Communication:** I2C
- **Output Interface:** UART terminal
- **Debug:** ST-Link

### Verified I2C Pins
- **SCL:** PB8  
- **SDA:** PB9

---

## Core Features

### I2C Peripheral Bring-Up

Successfully configured and validated the I2C bus by understanding and applying:

- SDA / SCL signaling
- Open-drain outputs
- Pull-up resistor requirements
- START / STOP conditions
- ACK / NACK behavior
- 7-bit device addressing
- Multi-device shared bus concepts

An I2C scanner was also used to detect active devices on the bus.

Detected devices:

- OLED Display → `0x3C`

---

### Sensor Communication Verification

The BME280 identity register was read to confirm communication:

- **Register:** `0xD0`
- **Expected Chip ID:** `0x60`

Successful readback verified correct bus operation and sensor connectivity.

---

## Modular Firmware Design

The project was intentionally structured into multiple files instead of using a monolithic `main.c`.

### File Structure

```text
Core/Src/main.c
Core/Src/bme280.c
Core/Inc/bme280.h
```

Concepts applied:

- Declarations vs definitions
- Header organization
- `extern` usage
- Separation of concerns
- Reusable driver structure

---

## Sensor Configuration

The BME280 was manually configured through register writes.

### Control Registers Used

| Register | Purpose |
|--------|---------|
| `0xF2` | Humidity oversampling |
| `0xF4` | Temperature / pressure oversampling + mode |
| `0xF5` | Filter / standby / config |

This required decoding datasheet bitfields rather than copying predefined values blindly.

---

## Raw Data Acquisition

Measurement registers from `0xF7` to `0xFE` were read and reconstructed into:

- Raw pressure ADC value
- Raw temperature ADC value
- Raw humidity ADC value

This required handling packed multi-byte data fields, including 20-bit values spread across multiple registers.

---

## Bitwise Operations Applied

The project involved practical use of:

- Left shift (`<<`)
- Right shift (`>>`)
- Bitwise OR (`|`)
- Packed field reconstruction
- Multi-byte register assembly

These operations are core embedded firmware skills.

---

## Timer-Driven Scheduling

The firmware was upgraded from one-shot reads to periodic autonomous sampling using **TIM2**.

### Scheduling Model

- Timer update interrupt occurs periodically
- ISR sets a sampling flag
- Main loop performs sensor read and processing

This avoids blocking delays and follows good embedded scheduling discipline.

---

## Non-Blocking UART Output

Blocking UART transmission was replaced with:

```c
HAL_UART_Transmit_IT()
```

This introduced:

- Asynchronous transmission
- Improved CPU availability
- Better scalability than blocking serial output

---

## Calibration Data Loading

Factory calibration constants were read from sensor NVM and stored in firmware.

Loaded coefficients include:

### Temperature
- `dig_T1`
- `dig_T2`
- `dig_T3`

### Pressure
- `dig_P1` to `dig_P9`

### Humidity
- `dig_H1` to `dig_H6`

Special handling was required for humidity coefficients stored across split registers.

---

## Compensation Algorithms Implemented

### Temperature Compensation
Bosch compensation formula implemented to convert raw ADC values into:

- °C

### Pressure Compensation
Full 64-bit compensation path implemented to output:

- hPa

### Humidity Compensation
Humidity compensation implemented to output:

- %RH

---

## Real Hardware Results

Observed realistic measurements during testing:

- Ambient temperature values
- Pressure near **~910 hPa** (consistent with Bangalore elevation)
- Indoor humidity near **~63% RH**

These values validated both communication and compensation logic.

---

## Core Concepts Demonstrated

- I2C protocol implementation
- Hardware bring-up and debugging
- Register-level sensor configuration
- Datasheet interpretation
- Modular firmware architecture
- Timer-based scheduling
- Interrupt-driven UART communication
- Bitwise data reconstruction
- Fixed-point / integer compensation math
- Real-world sensor validation

---

## Applications

Architectures like this are used in:

- Weather stations
- IoT environmental monitors
- Smart HVAC systems
- Indoor air monitoring
- Portable instrumentation devices
- Sensor fusion platforms

---

## Tools & Environment

- STM32CubeIDE
- STM32 HAL
- Embedded C
- Linux development environment
- Git & GitHub

---

## Repository Structure

```text
BME280_I2C_Environmental_Monitor/
├── Core/
│   ├── Src/
│   │   ├── main.c
│   │   └── bme280.c
│   └── Inc/
│       └── bme280.h
├── Drivers/
├── BME280_I2C_Environmental_Monitor.ioc
├── STM32F446RETX_FLASH.ld
├── STM32F446RETX_RAM.ld
└── README.md
```

---

## Status

Fully functional environmental monitoring firmware running on STM32F446RE with real-time calibrated sensor output.
