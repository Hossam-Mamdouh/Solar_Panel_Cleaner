# Solar Panel Cleaner Project

## Overview
An automated solar panel cleaning system controlled via IR remote and RF communication. The system uses Arduino Uno to control DC motors for moving a cleaning mechanism up and down across solar panels.

## Project Photo

![Solar Panel Cleaner](Photos/Solar_Panel_Cleaner.png)

## Features
- **IR Remote Control**: Control the system using standard IR remote commands
- **RF Communication**: Wireless communication for remote monitoring and control
- **Variable Speed Control**: Adjustable cleaning speed using potentiometer input
- **Dual Motor Control**: Coordinated movement of two DC motors for cleaning mechanism
- **Real-time Feedback**: Serial monitor output for system status and debugging

## System Schematics

### Transmitter Circuit

The transmitter combines an IR receiver, RF ASK transmitter, status LED, potentiometer, and motor driver inputs.

![RF Transmitter Schematic](RF_Transmitter/Schematic_Diagram/RF_Tranmitter.jpg)

### Receiver Circuit

The receiver decodes the RF commands and controls two stepper-motor direction signals plus a shared step signal.

![RF Receiver Schematic](RF_Receiver/Schematic_Diagram/RF_Receiver.jpg)

### Arduino Reference Images

| Arduino Reference 1 | Arduino Reference 2 |
|---|---|
| ![Arduino 1](Schematics/Arduino_1.jpg) | ![Arduino 2](Schematics/Arduino_2.jpg) |

```mermaid
flowchart LR
    IR["IR remote"] -->|NEC signal| TX["Arduino Uno<br/>RF transmitter"]
    POT["Potentiometer"] --> TX
    TX -->|RF D / U / R / L| RX["Arduino Uno<br/>RF receiver"]
    RX --> MOTORS["Stepper motors"]
```

## Hardware Components

### RF Transmitter
- Arduino Uno development board
- IR receiver (NEC protocol)
- RF transmitter module
- LED indicator
- Variable resistor (potentiometer) for speed control
- Power supply system

### RF Receiver
- Microcontroller (Arduino Uno)
- RF receiver module
- Antenna 
- DC motors with H-bridge motor driver
- Power supply

## Pin Configuration
| Component | Pin | Description |
|-----------|-----|-------------|
| IR Receiver | 2 | Signal input from IR remote |
| LED Indicator | 3 | System status indicator |
| Motor Driver IN1 | 4 | Motor direction control |
| Motor Driver IN2 | 5 | Motor direction control |
| Motor Driver IN3 | 6 | Motor direction control |
| Motor Driver IN4 | 7 | Motor direction control |
| Motor Enable A | 9 | PWM control for Motor A |
| Motor Enable B | 10 | PWM control for Motor B |
| Speed Control | A0 | Analog input from potentiometer |

## IR Remote Commands
- **OK Button (0xFF38C7)**: Start automated cleaning cycle
- **Right Arrow (0xFF5AA5)**: Increase cleaning speed
- **Left Arrow (0xFF10EF)**: Decrease cleaning speed

## Operation
1. **Initialization**: System sets up pins, serial communication, RF driver, and IR receiver
2. **Standby Mode**: Waits for IR remote commands
3. **Cleaning Cycle**: 
   - Press OK to start automatic cleaning
   - System reads speed setting from potentiometer
   - Moves cleaning mechanism down, then up
   - Sends RF status updates during operation
4. **Speed Adjustment**: Use left/right arrows to adjust cleaning speed in real-time

## File Structure
```
Solar_Panel_Cleaner/
├── RF_Transmitter/
│   ├── src/
│   │   ├── main.cpp          # Main program logic
│   │   └── IrNec.cpp         # IR receiver implementation
│   ├── include/
│   │   ├── main.h            # Main header with definitions
│   │   └── IrNec.h           # IR receiver header
│   ├── Schematic_Diagram/    # Circuit diagrams
│   ├── Demo/                 # Demo videos/images
│   ├── platformio.ini        # PlatformIO configuration
│   └── README1.md            # Transmitter documentation
├── RF_Receiver/
│   ├── src/
│   │   └── main.cpp          # Receiver main program
│   ├── include/
│   │   └── main.h            # Receiver header
│   ├── Schematic_Diagram/    # Circuit diagrams
│   ├── Demo/                 # Demo videos/images
│   ├── platformio.ini        # PlatformIO configuration
│   └── README2.md            # Receiver documentation
└── README.md                 # This file
```

## Dependencies
- **RadioHead Library**: RF communication (ASK modulation)
- **Arduino Core**: Basic Arduino functionality
- **Custom IrNec Library**: IR receiver handling

## Build Instructions
1. Install PlatformIO IDE or VS Code with PlatformIO extension
2. Open project folder in PlatformIO
3. Install dependencies: `pio lib install`
4. Build project: `pio run`
5. Upload to device: `pio run --target upload`
6. Open serial monitor (9600 baud) for system feedback

## Configuration
Edit the configuration parameters in the main source files:
- RF frequency
- Baud rate
- Pin assignments

## Usage
### RF Transmitter Setup
1. Connect IR receiver module to Arduino Uno
2. Connect RF transmitter module
3. Connect LED indicator and potentiometer
4. Upload firmware
5. Test with IR remote

### RF Receiver Setup
1. Connect RF receiver module to microcontroller
2. Connect motor driver and DC motors
3. Configure pin assignments in source code
4. Upload firmware
5. Monitor serial output for received data

## Usage Notes
- Ensure proper power supply for motors and Arduino
- Verify IR remote codes match your specific remote
- Test motor directions before full operation
- Monitor serial output for troubleshooting
- Adjust speed carefully to prevent damage to solar panels

## Safety Considerations
- Always test the system without actual solar panels first
- Ensure motors are properly secured and aligned
- Use appropriate power ratings for motor driver
- Include emergency stop mechanisms in final implementation

## RF Protocol
The system transmits single-character commands:
- 'D': Moving down
- 'U': Moving up  
- 'R': Speed increased
- 'L': Speed decreased

## Author
Hossam Mamdouh

## Contributing
Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.

## License
This project is open source and available under the MIT License.