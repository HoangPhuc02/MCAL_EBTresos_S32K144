# Project Configuration Guide

## EB Tresos Studio Configuration

### Prerequisites
- EB Tresos Studio 26.x or later
- MCAL plugin for S32K144
- AUTOSAR 4.4 modules

### Configuration Steps

#### 1. Create New Project
- Open EB Tresos Studio
- File → New → EB Tresos Project
- Select S32K144 as target MCU
- Choose AUTOSAR 4.4

#### 2. Configure MCU Module
- Clock Configuration:
  - SOSC: 8 MHz external crystal
  - SPLL: 160 MHz
  - Core Clock: 80 MHz
  - Bus Clock: 40 MHz
  - Flash Clock: 26.67 MHz

#### 3. Configure PORT Module
- Board 1 Pins:
  - PTD15: Status LED (Output)
  - PTC6: CAN0_TX
  - PTC7: CAN0_RX

- Board 2 Pins:
  - PTB0: ADC0_SE12 (Analog Input)
  - PTD15: Red LED (Output)
  - PTD16: Green LED (Output)
  - PTD0: Blue LED (Output)
  - PTC6: CAN0_TX
  - PTC7: CAN0_RX

#### 4. Configure DIO Module
- Map GPIO channels for LED control
- Configure pull-up/pull-down as needed

#### 5. Configure CAN Module
- CAN Controller 0:
  - Baudrate: 500 kbps
  - Bit Timing:
    - Prescaler: 2
    - PropSeg: 7
    - PhaseSeg1: 4
    - PhaseSeg2: 1
    - RJW: 1
    - SJW: 1

- Hardware Objects:
  - HTH 0: ADC Data Transmission (Board 2)
  - HTH 1: Error Report Transmission (Board 2)
  - HRH 0: Status Feedback Reception (Board 2)
  - HTH 0: Status Feedback Transmission (Board 1)
  - HRH 0: ADC Data Reception (Board 1)
  - HRH 1: Error Report Reception (Board 1)

#### 6. Configure ADC Module (Board 2 only)
- ADC Group Configuration:
  - Group Name: ADC_GROUP_SENSORS
  - Conversion Mode: One-shot
  - Trigger Source: Software
  - Resolution: 12-bit
  - Channels:
    - ADC0_SE12 (PTB0)
    - ADC0_SE13 (Additional channel)

#### 7. Configure GPT Module
- Timer for periodic tasks
- Resolution: 1ms
- Mode: Continuous

#### 8. Configure DET Module
- Enable Development Error Detection
- Configure error hooks

#### 9. Configure EcuM Module
- Define initialization sequence
- Configure sleep modes if needed

#### 10. Generate Code
- Select all modules
- Click "Generate Code"
- Output directory: Build/cfg/

## Hardware Connection

### CAN Bus Wiring
```
Board 1                 Board 2
CAN_H (PTC6) ----+----  CAN_H (PTC6)
                 |
              120Ω (termination)
                 |
CAN_L (PTC7) ----+----  CAN_L (PTC7)
GND          ------------  GND
```

### Power Supply
- 5V DC regulated power supply
- Separate grounds connected

### LED Connections (Board 2)
- Red LED: PTD15 → Resistor (330Ω) → LED → GND
- Green LED: PTD16 → Resistor (330Ω) → LED → GND
- Blue LED: PTD0 → Resistor (330Ω) → LED → GND

### ADC Sensor (Board 2)
- Potentiometer: VCC → POT → PTB0 → GND
- Or any 0-3.3V analog signal source

## Memory Configuration

### Flash Memory Layout
```
0x00000000 - 0x000003FF: Interrupt Vectors
0x00000400 - 0x0001FFFF: Application Code
0x00020000 - 0x0003FFFF: Data/Configuration
0x1FFF0000 - 0x1FFFFFFF: RAM
```

### Linker Script Sections
- .text: Code section
- .rodata: Read-only data
- .data: Initialized data
- .bss: Uninitialized data
- .stack: Stack section

## Notes
- Always update both board configurations when changing CAN protocol
- Test CAN communication before full integration
- Use proper termination resistors (120Ω at both ends)
