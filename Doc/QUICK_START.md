# Quick Start Guide

## Getting Started with MCAL_EBTresos_S32K144

### 1. Hardware Setup

#### Required Components
- 2× S32K144 Development Boards
- 2× CAN Transceivers (TJA1050 or similar)
- 2× 120Ω CAN termination resistors
- 1× Potentiometer (10kΩ) for ADC input
- 3× LEDs (Red, Green, Blue) with resistors
- Power supply (5V/12V)
- USB cables for programming

#### Connections
1. Connect CAN_H and CAN_L between boards
2. Add 120Ω termination resistors at both ends
3. Connect potentiometer to PTB0 (Board 2)
4. Connect LEDs to PTD15, PTD16, PTD0 (Board 2)
5. Connect status LED to PTD15 (Board 1)

### 2. Software Setup

#### Install Required Tools
```bash
# EB Tresos Studio
- Download from Elektrobit website
- Install MCAL plugin for S32K144

# S32 Design Studio
- Download from NXP website
- Install GCC ARM toolchain
```

#### Clone or Download Project
```bash
cd S32DS_EBTresos_Workspace
# Project should be in MCAL_EBTresos_S32K144 folder
```

### 3. Configuration with EB Tresos

#### For Board 1 (Error Logger)
```bash
1. Open EB Tresos Studio
2. Import project from config/ folder
3. Select configuration: Board1_Config.xdm
4. Generate code: Project → Generate
5. Code will be generated in Build/cfg/
```

#### For Board 2 (ADC & LED)
```bash
1. Open EB Tresos Studio
2. Import project from config/ folder
3. Select configuration: Board2_Config.xdm
4. Generate code: Project → Generate
5. Code will be generated in Build/cfg/
```

### 4. Building the Project

#### Build Board 1
```bash
cd MCAL_EBTresos_S32K144
make BOARD=BOARD1 all
```

#### Build Board 2
```bash
cd MCAL_EBTresos_S32K144
make BOARD=BOARD2 all
```

### 5. Flash to Hardware

#### Using S32 Design Studio
1. Open S32DS
2. Import existing project
3. Select Debug Configuration
4. Flash and debug

#### Using J-Link
```bash
JLinkExe -device S32K144 -if SWD -speed 4000
loadfile Build/MCAL_S32K144_CAN_BOARD1.hex
r
g
q
```

### 6. Testing

#### Initial Test
1. Power on both boards
2. Check status LEDs
3. Rotate potentiometer on Board 2
4. Observe LED changes

#### CAN Communication Test
1. Open CAN analyzer tool
2. Monitor messages:
   - 0x100: ADC data from Board 2
   - 0x101: Error reports
   - 0x102: Status feedback from Board 1

#### Debug Output
- Connect UART (115200 baud)
- View debug messages

### 7. Common Issues

#### Problem: CAN not communicating
Solution:
- Check termination resistors (120Ω)
- Verify CAN_H and CAN_L connections
- Check CAN baudrate configuration

#### Problem: ADC reading zero
Solution:
- Check potentiometer connection
- Verify VREFH/VREFL configuration
- Check ADC channel mapping

#### Problem: LEDs not working
Solution:
- Check GPIO configuration
- Verify resistor values (330Ω)
- Test with simple LED blink

### 8. Next Steps

- Modify CAN message structure
- Add more ADC channels
- Implement advanced error handling
- Add persistent error logging
- Implement bootloader

## Support

For issues and questions:
- Check documentation in Doc/ folder
- Review example code
- Check AUTOSAR specification

Happy coding! 🚀
