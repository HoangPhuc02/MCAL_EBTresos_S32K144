# MCAL EBTresos S32K144 - Dual Board CAN Communication Project

## 📋 Mô Tả Dự Án

Dự án AUTOSAR MCAL sử dụng hai board S32K144 giao tiếp qua CAN Bus, được phát triển với EB Tresos Studio và S32 Design Studio.

### Chức Năng Chính

#### **Board 1 - Error Logging System**
- Thu thập và lưu trữ dữ liệu log lỗi
- Nhận thông tin lỗi từ Board 2 qua CAN
- Quản lý bộ nhớ lưu trữ log
- Gửi status feedback qua CAN

#### **Board 2 - ADC Sensor & LED Control**
- Đọc giá trị ADC từ cảm biến analog (tương tự vô lăng)
- Xử lý và gửi dữ liệu qua CAN
- Điều khiển LED báo tín hiệu
- Phát hiện và báo cáo lỗi đến Board 1

## 🏗️ Cấu Trúc Dự Án

```
MCAL_EBTresos_S32K144/
├── Autosar/              # AUTOSAR BSW modules
│   ├── Mcal/            # MCAL drivers (ADC, CAN, DIO, GPIO, etc.)
│   ├── CanIf/           # CAN Interface
│   ├── Det/             # Development Error Tracer
│   ├── EcuM/            # ECU State Manager
│   └── Os/              # Operating System
├── Board1_ErrorLog/      # Board 1 application code
│   ├── src/             # Source files
│   └── include/         # Header files
├── Board2_ADC_LED/       # Board 2 application code
│   ├── src/             # Source files
│   └── include/         # Header files
├── Common/               # Shared code between boards
│   ├── src/             # Common source files
│   └── include/         # Common header files
├── Build/                # Build output
│   ├── cfg/             # Build configuration
│   └── obj/             # Object files
├── config/               # EB Tresos configuration files
├── Linker/               # Linker scripts
└── Doc/                  # Documentation
```

## 🔧 MCAL Modules Được Sử Dụng

| Module | Mô Tả | Board 1 | Board 2 |
|--------|-------|---------|---------|
| **CAN** | CAN communication driver | ✅ | ✅ |
| **ADC** | Analog-to-Digital Converter | ❌ | ✅ |
| **DIO** | Digital Input/Output | ✅ | ✅ |
| **PORT** | Port configuration | ✅ | ✅ |
| **MCU** | Microcontroller Unit driver | ✅ | ✅ |
| **GPT** | General Purpose Timer | ✅ | ✅ |
| **FLS** | Flash memory driver | ✅ | ❌ |
| **DET** | Development Error Tracer | ✅ | ✅ |

## 🚀 Yêu Cầu Hệ Thống

### Phần Mềm
- **EB Tresos Studio**: Version 26.x hoặc cao hơn
- **S32 Design Studio**: Version 3.4 hoặc cao hơn
- **GCC ARM Embedded Toolchain**: 10.3.1 hoặc tương thích
- **MCAL Package**: S32K144 AUTOSAR 4.4

### Phần Cứng
- 2x NXP S32K144 Development Board
- CAN Transceivers (TJA1050 hoặc tương đương)
- ADC Sensor/Potentiometer (cho Board 2)
- LED indicators
- CAN Bus cable

## 📡 CAN Communication Protocol

### CAN Message IDs

| Message ID | Direction | Mô Tả | DLC |
|------------|-----------|-------|-----|
| `0x100` | Board2 → Board1 | ADC sensor data | 8 |
| `0x101` | Board2 → Board1 | Error report | 8 |
| `0x102` | Board1 → Board2 | Status feedback | 4 |
| `0x103` | Board2 → Board1 | LED status | 2 |

### Data Format

#### ADC Data (0x100)
```
Byte 0-1: ADC Channel 0 value (uint16)
Byte 2-3: ADC Channel 1 value (uint16)
Byte 4-5: Timestamp (uint16)
Byte 6-7: Checksum
```

#### Error Report (0x101)
```
Byte 0: Error Code
Byte 1: Error Severity
Byte 2-5: Timestamp (uint32)
Byte 6-7: Reserved
```

## 🔌 Hardware Configuration

### Board 1 - Error Log
- **CAN**: FLEXCAN0 (500 kbps)
- **Flash**: For log storage
- **LED**: Status indicator on PTD15
- **Debug UART**: LPUART1 (115200 baud)

### Board 2 - ADC & LED
- **CAN**: FLEXCAN0 (500 kbps)
- **ADC**: ADC0_SE12 (PTB0) - Analog input
- **LED**: 
  - Red LED: PTD15 (Error signal)
  - Green LED: PTD16 (Normal signal)
  - Blue LED: PTD0 (CAN activity)
- **Debug UART**: LPUART1 (115200 baud)

## 📝 Hướng Dẫn Build

### 1. Cấu Hình EB Tresos
```bash
# Mở EB Tresos Studio
# Import project từ thư mục config/
# Generate code cho Board 1 hoặc Board 2
```

### 2. Build với Makefile
```bash
cd MCAL_EBTresos_S32K144

# Build cho Board 1
make BOARD=BOARD1 all

# Build cho Board 2
make BOARD=BOARD2 all

# Clean build
make clean
```

### 3. Flash vào Board
```bash
# Flash Board 1
make BOARD=BOARD1 flash

# Flash Board 2
make BOARD=BOARD2 flash
```

## 🧪 Testing

### Test Cases
1. **CAN Communication Test**: Kiểm tra kết nối CAN giữa 2 board
2. **ADC Reading Test**: Đọc và gửi giá trị ADC
3. **LED Control Test**: Điều khiển LED theo dữ liệu nhận
4. **Error Logging Test**: Ghi và đọc log lỗi
5. **End-to-End Test**: Test toàn bộ hệ thống

### Debug
- Sử dụng UART debug output
- J-Link debugger với S32DS
- CAN analyzer tool để monitor bus

## 📚 Tài Liệu Tham Khảo

- [S32K144 Reference Manual](Doc/)
- [AUTOSAR 4.4 Specification](https://www.autosar.org/)
- [EB Tresos User Guide](Doc/)
- [CAN Bus Protocol](Doc/)

## ⚠️ Lưu Ý

1. **CAN Bus Termination**: Đảm bảo có 120Ω termination resistor ở hai đầu bus
2. **Power Supply**: Sử dụng nguồn ổn định 5V/12V cho board
3. **ADC Reference**: Cấu hình VREFH/VREFL đúng cho ADC
4. **Clock Configuration**: PLL được cấu hình cho 80MHz core clock

## 🤝 Contributing

Để đóng góp cho dự án:
1. Fork repository
2. Tạo feature branch
3. Commit changes
4. Push và tạo Pull Request

## 📄 License

Dự án này được phát triển cho mục đích học tập và nghiên cứu.

## 📧 Contact

Nếu có thắc mắc hoặc vấn đề, vui lòng tạo issue trong repository.

---
**Version**: 1.0.0  
**Last Updated**: January 2026  
**Target**: NXP S32K144 AUTOSAR MCAL
