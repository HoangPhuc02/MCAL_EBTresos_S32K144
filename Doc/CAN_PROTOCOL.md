# CAN Protocol Specification

## Message Format

### Message ID: 0x100 - ADC Data
**Direction:** Board 2 → Board 1  
**DLC:** 8 bytes  
**Frequency:** 20 Hz (every 50ms)

| Byte | Description | Type | Range |
|------|-------------|------|-------|
| 0 | ADC Channel 0 Low Byte | uint8 | 0-255 |
| 1 | ADC Channel 0 High Byte | uint8 | 0-15 |
| 2 | ADC Channel 1 Low Byte | uint8 | 0-255 |
| 3 | ADC Channel 1 High Byte | uint8 | 0-15 |
| 4 | Timestamp Low Byte | uint8 | 0-255 |
| 5 | Timestamp High Byte | uint8 | 0-255 |
| 6 | Checksum 1 | uint8 | XOR of bytes 0-3 |
| 7 | Checksum 2 | uint8 | XOR of bytes 4-5 |

**Example:**
```
ID: 0x100
Data: [0x20, 0x03, 0x50, 0x05, 0x10, 0x00, 0x23, 0x10]
ADC0: 0x0320 = 800 (decimal)
ADC1: 0x0550 = 1360 (decimal)
Timestamp: 0x0010 = 16
```

---

### Message ID: 0x101 - Error Report
**Direction:** Board 2 → Board 1  
**DLC:** 8 bytes  
**Frequency:** On error event

| Byte | Description | Type | Range |
|------|-------------|------|-------|
| 0 | Error Code | uint8 | See error codes |
| 1 | Severity Level | uint8 | 0-Critical, 1-Major, 2-Minor |
| 2 | Timestamp Byte 0 | uint8 | LSB |
| 3 | Timestamp Byte 1 | uint8 | |
| 4 | Timestamp Byte 2 | uint8 | |
| 5 | Timestamp Byte 3 | uint8 | MSB |
| 6 | Reserved | uint8 | 0x00 |
| 7 | Reserved | uint8 | 0x00 |

**Error Codes:**
- `0x01`: ADC Fault
- `0x02`: CAN Communication Fault
- `0x03`: Sensor Fault
- `0x04`: Overcurrent Detected
- `0x05`: Voltage Out of Range
- `0x10-0xFF`: User defined

**Example:**
```
ID: 0x101
Data: [0x01, 0x01, 0x10, 0x27, 0x00, 0x00, 0x00, 0x00]
Error: ADC Fault (0x01)
Severity: Major (0x01)
Timestamp: 0x00002710 = 10000ms
```

---

### Message ID: 0x102 - Status Feedback
**Direction:** Board 1 → Board 2  
**DLC:** 4 bytes  
**Frequency:** 10 Hz (every 100ms)

| Byte | Description | Type | Range |
|------|-------------|------|-------|
| 0 | Error Count Low Byte | uint8 | 0-255 |
| 1 | Error Count High Byte | uint8 | 0-255 |
| 2 | Counter Low Byte | uint8 | 0-255 |
| 3 | Counter High Byte | uint8 | 0-255 |

**Example:**
```
ID: 0x102
Data: [0x05, 0x00, 0x64, 0x00]
Error Count: 5
Counter: 100
```

---

### Message ID: 0x103 - LED Status
**Direction:** Board 2 → Board 1  
**DLC:** 2 bytes  
**Frequency:** On LED state change

| Byte | Description | Type | Range |
|------|-------------|------|-------|
| 0 | LED State Bitmap | uint8 | Bit 0-Red, 1-Green, 2-Blue |
| 1 | Reserved | uint8 | 0x00 |

**LED State Bitmap:**
```
Bit 0: Red LED   (1=ON, 0=OFF)
Bit 1: Green LED (1=ON, 0=OFF)
Bit 2: Blue LED  (1=ON, 0=OFF)
Bits 3-7: Reserved
```

**Example:**
```
ID: 0x103
Data: [0x03, 0x00]
LED State: 0b00000011
Red: ON, Green: ON, Blue: OFF (Yellow)
```

---

## CAN Bus Configuration

### Physical Layer
- **Standard:** CAN 2.0B
- **Baudrate:** 500 kbps
- **Bit Timing:**
  - Sample Point: 87.5%
  - Prescaler: 2
  - Prop Seg: 7
  - Phase Seg1: 4
  - Phase Seg2: 1
  - SJW: 1

### Network Topology
```
[Board 1] ----[120Ω]---- CAN Bus ----[120Ω]---- [Board 2]
```

### Error Handling
- CAN error frames handled automatically
- Application error counter for diagnostics
- Automatic retransmission on bus-off

## Message Priority
1. Error Report (0x101) - Highest
2. Status Feedback (0x102)
3. ADC Data (0x100)
4. LED Status (0x103) - Lowest
