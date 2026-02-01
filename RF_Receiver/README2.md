# Solar Panel Cleaner

## Description
A PlatformIO project for RF signal reception and processing.

## Hardware Requirements
- Microcontroller (Arduino Uno)
- RF receiver module
- Antenna 
- Power supply

## Software Requirements
- PlatformIO Core
- Required libraries (specified in platformio.ini)

## Installation
1. Clone this repository
2. Open in PlatformIO IDE
3. Install dependencies: `pio lib install`
4. Build project: `pio run`
5. Upload to device: `pio run --target upload`

## Usage
1. Connect RF receiver module to microcontroller
2. Configure pin assignments in source code
3. Upload firmware
4. Monitor serial output for received data

## Configuration
Edit the configuration parameters in the main source file:
- RF frequency
- Baud rate
- Pin assignments

## Author
Hossam Mamdouh

## License
This project is open source and available under the MIT License.

## Contributing
Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.
