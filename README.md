# STM32 + ESP32 + Arduino UNO CAN-to-LoRa Wireless Communication Using MCP2515

### DHT11 Temperature & Humidity Monitoring System

## Project Overview

This project demonstrates **long-range wireless temperature and humidity
monitoring using STM32F4, ESP32, MCP2515 CAN controller modules, and
SX1278 (Ra-02) LoRa modules**.

The STM32F4 reads temperature and humidity data from a DHT11 sensor
using register-level (Bare-Metal CMSIS) programming. The sensor readings
are transmitted through the CAN Bus using an MCP2515 CAN controller.

The ESP32 receives the CAN data through a second MCP2515 module. It
converts the received temperature and humidity values into an ASCII data
packet and transmits the packet wirelessly using an SX1278 (Ra-02) LoRa
module.

At the receiver side, another SX1278 LoRa module connected to an Arduino
UNO receives the wireless packet. The Arduino UNO extracts the
temperature and humidity values and displays them on a 16x2 I2C LCD. The
received packet information, RSSI, and SNR are also displayed on the
Arduino UNO Serial Monitor.

This project demonstrates practical implementation of **Bare-Metal
Embedded C, DHT11 sensor interfacing, SPI communication, I2C
communication, CAN Bus communication, ESP32 interfacing, and long-range
LoRa wireless communication**.

## System Architecture

``` text
                 STM32F4
                    |
                  DHT11
             Temperature &
                Humidity
                    |
                    |
              SPI Communication
                    |
                 MCP2515
               CAN Transmitter
                    |
                    |
             CAN BUS (2 Wires)
               CAN_H / CAN_L
                    |
                    |
                 MCP2515
                CAN Receiver
                    |
              SPI Communication
                    |
                  ESP32
             CAN-to-LoRa Gateway
                    |
              SPI Communication
                    |
             SX1278 / Ra-02
              LoRa Transmitter
                    |
                    |
             433 MHz LoRa Link
                    |
                    |
             SX1278 / Ra-02
               LoRa Receiver
                    |
              SPI Communication
                    |
                Arduino UNO
                    |
              +-----+------+
              |            |
           Serial       I2C LCD
          Monitor        16x2
        RSSI / SNR    Temp / Humidity
```

## Hardware Requirements

  Component                                         Quantity
  ------------------------------------- --------------------
  STM32F4 Development Board                                1
  ESP32 DevKit V1                                          1
  Arduino UNO                                              1
  MCP2515 CAN Module                                       2
  DHT11 Temperature & Humidity Sensor                      1
  SX1278 / Ra-02 LoRa Module                               2
  16x2 I2C LCD Display                    1 or more, as used
  CAN Bus Twisted Pair Wires                           1 Set
  120Ω CAN Termination Resistors                           2
  433 MHz Antennas                                         2
  Jumper Wires                                   As required
  Regulated Power Supplies                       As required

## Hardware Connections

### 1. STM32F4 -- DHT11 Sensor

  DHT11 Pin   STM32F4 Pin
  ----------- ----------------------------------------------
  VCC         3.3V, subject to sensor module specification
  DATA        PA1
  GND         GND

### 2. STM32F4 -- MCP2515 CAN Transmitter

  MCP2515 Pin   STM32F4 Pin
  ------------- -------------------------------------
  VCC           Module-compatible supply
  GND           GND
  SCK           PA5
  SO (MISO)     PA6
  SI (MOSI)     PA7
  CS            PB6
  INT           Not used in the supplied STM32 code

**Communication Interface:** SPI1

### 3. STM32F4 -- 16x2 I2C LCD

  LCD Pin   STM32F4 Pin
  --------- ---------------------------------------
  VCC       According to LCD module specification
  GND       GND
  SCL       PB8
  SDA       PB9

**I2C Address:** `0x27`

### 4. CAN Bus Connections -- MCP2515 Modules

  STM32 Side MCP2515   ESP32 Side MCP2515
  -------------------- --------------------
  CAN_H                CAN_H
  CAN_L                CAN_L
  GND                  GND

Use 120Ω termination resistors at the two physical ends of the CAN bus.

**Important:** MCP2515 is a CAN controller, not a CAN transceiver.
Ensure both MCP2515 modules include compatible CAN transceivers. Check
the module supply-voltage requirements, onboard termination, and
oscillator frequency before powering the system.

### 5. ESP32 -- MCP2515 CAN Receiver

  MCP2515 Pin   ESP32 DevKit V1 Pin
  ------------- --------------------------
  VCC           Module-compatible supply
  GND           GND
  SCK           GPIO 18
  SO (MISO)     GPIO 19
  SI (MOSI)     GPIO 23
  CS            GPIO 5
  INT           GPIO 27

**Communication Interface:** VSPI

### 6. ESP32 -- SX1278 / Ra-02 LoRa Transmitter

  Ra-02 Pin   ESP32 DevKit V1 Pin
  ----------- ---------------------
  VCC         Regulated 3.3V
  GND         GND
  SCK         GPIO 14
  MISO        GPIO 12
  MOSI        GPIO 13
  NSS / CS    GPIO 26
  RESET       GPIO 25
  DIO0        GPIO 33

**Communication Interface:** Separate HSPI bus

The ESP32 uses separate SPI configurations for the MCP2515 and LoRa
module in the supplied arrangement. Keep their chip-select pins
independent and ensure the inactive device's CS line remains HIGH.

**ESP32 GPIO Note:** GPIO12 is a strapping pin on the ESP32. If it
causes boot problems with the connected LoRa module, use a suitable
alternative GPIO (for example GPIO32) for LoRa MISO and update the
firmware pin definition.

### 7. ESP32 -- 16x2 I2C LCD (if connected)

  LCD Pin   ESP32 Pin
  --------- ---------------------------------------
  VCC       According to LCD module specification
  GND       GND
  SDA       GPIO 21
  SCL       GPIO 22

**I2C Address:** `0x27`

### 8. Arduino UNO -- SX1278 / Ra-02 LoRa Receiver

  Ra-02 Pin   Arduino UNO Pin
  ----------- -----------------
  VCC         Regulated 3.3V
  GND         GND
  SCK         D13
  MISO        D12
  MOSI        D11
  NSS / CS    D10
  RESET       D9
  DIO0        D2

**Communication Interface:** SPI

**Important Voltage Warning:** The Arduino UNO uses 5V logic, while the
Ra-02 is a 3.3V device. Use suitable logic-level shifting for UNO output
signals connected to the Ra-02, including SCK, MOSI, NSS, and RESET. Do
not connect 5V signals directly to the LoRa module. Use a stable
regulated 3.3V supply and common GND.

### 9. Arduino UNO -- 16x2 I2C LCD

  LCD Pin   Arduino UNO Pin
  --------- ---------------------------------------
  VCC       According to LCD module specification
  GND       GND
  SDA       A4
  SCL       A5

**I2C Address:** `0x27`

## CAN Communication Configuration

  Parameter         Configuration
  ----------------- --------------------
  CAN Controller    MCP2515
  CAN Protocol      CAN 2.0
  CAN Speed         125 kbps
  MCP2515 Crystal   8 MHz assumed
  CAN Identifier    `0x123`
  Frame Format      Standard 11-bit ID
  Data Length       2 Bytes

### CAN Data Format

The STM32F4 transmits two bytes of DHT11 sensor information.

  Data Byte   Description     Example
  ----------- ------------- ---------
  Byte 0      Temperature        28°C
  Byte 1      Humidity            65%

Example CAN Frame:

``` text
CAN ID : 0x123
DLC    : 2
DATA   : 28 65
```

The ESP32 receives the CAN frame and extracts the temperature and
humidity values.

## LoRa Communication Configuration

  Parameter                Configuration
  ------------------------ ----------------
  LoRa Module              SX1278 / Ra-02
  Operating Frequency      433 MHz
  Spreading Factor         SF7
  Bandwidth                125 kHz
  Coding Rate              4/5
  Sync Word                `0x12`
  CRC                      Enabled
  ESP32 TX Power Setting   17 dBm

The ESP32 LoRa transmitter and Arduino UNO LoRa receiver must use
matching frequency and radio parameters.

### LoRa Data Format

The ESP32 converts the received CAN values into an ASCII packet.

Example:

``` text
T:28,H:65
```

  Field   Description              Example
  ------- ------------------------ ---------
  `T`     Temperature in °C        28
  `H`     Relative humidity in %   65

The Arduino UNO receives this packet, parses the values, and displays
them on the LCD.

## Software Requirements

### STM32F4 Development

-   STM32CubeIDE or a compatible ARM embedded C toolchain
-   STM32F4 CMSIS Device Headers
-   STM32F4 startup and system files for the selected MCU
-   Bare-Metal Register-Level Programming

### ESP32 Development

-   Arduino IDE
-   ESP32 Board Support Package
-   SPI Library
-   Wire Library
-   LoRa Library by Sandeep Mistry
-   MCP_CAN-compatible MCP2515 Library
-   LiquidCrystal_I2C Library, if using the ESP32 LCD

### Arduino UNO Development

-   Arduino IDE
-   LoRa Library by Sandeep Mistry
-   SPI Library
-   Wire Library
-   LiquidCrystal_I2C Library

## Program Description

### STM32F4 -- DHT11 and CAN Transmitter

The STM32F4 performs the following operations:

1.  Initializes the DWT cycle counter for microsecond timing.
2.  Configures GPIO PA1 for DHT11 sensor communication.
3.  Initializes I2C communication for the LCD on PB8 and PB9.
4.  Initializes SPI1 for MCP2515 communication.
5.  Initializes and configures the MCP2515 for 125 kbps CAN
    communication.
6.  Reads temperature and humidity from the DHT11 sensor.
7.  Validates the DHT11 checksum.
8.  Packs temperature and humidity into two CAN data bytes.
9.  Transmits the CAN frame using Standard CAN ID `0x123`.
10. Updates the LCD and diagnostic status counters.

### ESP32 -- CAN-to-LoRa Transmitter

The ESP32 performs the following operations:

1.  Initializes SPI communication with the MCP2515 CAN module.
2.  Initializes a separate HSPI bus for the SX1278 LoRa module.
3.  Initializes the LoRa radio using the configured 433 MHz parameters.
4.  Initializes the I2C LCD, if connected.
5.  Configures the MCP2515 for 125 kbps CAN communication.
6.  Checks for available CAN messages.
7.  Receives the CAN frame with ID `0x123`.
8.  Extracts temperature from data byte 0 and humidity from data byte 1.
9.  Formats the values into an ASCII packet such as `T:28,H:65`.
10. Transmits the packet through the SX1278 LoRa module.

### Arduino UNO -- LoRa Receiver

The Arduino UNO performs the following operations:

1.  Initializes SPI communication with the SX1278 LoRa module.
2.  Initializes the I2C LCD display.
3.  Configures the LoRa receiver with matching radio parameters.
4.  Checks for incoming LoRa packets.
5.  Reads the received packet into a character buffer.
6.  Parses temperature and humidity from the packet.
7.  Displays the readings on the 16x2 I2C LCD.
8.  Prints the received packet and sensor values to the Serial Monitor.
9.  Displays packet count, RSSI, and SNR information.

## Expected Output

*The following readings are illustrative examples.*

### STM32F4 LCD Output

``` text
Temp: 28 C
Humidity: 65%
```

### ESP32 Serial Monitor Output

``` text
CAN receiver ready.
LoRa transmitter ready.

CAN ID: 0x123
Temperature: 28 C
Humidity: 65 %

LoRa Packet Sent: T:28,H:65
```

### Arduino UNO Serial Monitor Output

``` text
LoRa Receiver Ready.
Waiting for LoRa Data...

Packet Count: 1
Received: T:28,H:65
Temperature: 28 C
Humidity: 65 %
RSSI: -45 dBm
SNR: 9.5 dB
```

### Arduino UNO I2C LCD Output

``` text
Temp: 28 C
Humidity: 65%
```

## Key Learning Outcomes

-   STM32F4 Register-Level Programming
-   Bare-Metal Embedded C Programming
-   DHT11 Sensor Interfacing
-   SPI Protocol Implementation
-   I2C Protocol Implementation
-   MCP2515 CAN Controller Configuration
-   CAN Bus Data Transmission and Reception
-   CAN-to-LoRa Gateway Design
-   ESP32 Hardware Interfacing
-   SX1278 / Ra-02 LoRa Communication
-   Wireless Sensor Data Transmission
-   Arduino UNO LoRa Reception
-   LCD Interfacing
-   RSSI and SNR Monitoring
-   Multi-Microcontroller Embedded System Design

## Applications

-   Long-Range Temperature and Humidity Monitoring
-   Wireless Environmental Monitoring
-   Industrial Sensor Monitoring
-   Remote Data Acquisition Systems
-   Distributed Sensor Networks
-   CAN-Based Embedded Systems
-   Industrial Automation and Monitoring
-   Wireless Communication Prototyping

## Future Improvements

-   Add multiple CAN sensor nodes.
-   Add more environmental sensors.
-   Implement CAN message filtering and error handling.
-   Add packet sequence numbers and data validation.
-   Implement LoRa acknowledgement and retransmission.
-   Add data logging to an SD card.
-   Develop an IoT-based remote monitoring dashboard.
-   Add battery-powered operation and power management.
-   Evaluate communication range under different environments.

## Important Technical Notes

-   **STM32 clock configuration:** The supplied STM32 source assumes
    `CPU_HZ = 16000000U` for timing. Verify that this matches the actual
    clock configuration of the selected STM32F4 board.
-   **MCP2515 oscillator:** The CAN timing configuration assumes an 8
    MHz MCP2515 crystal. Verify the oscillator fitted to each module.
-   **CAN transceiver:** MCP2515 is only the CAN controller. A CAN
    transceiver is required for the CANH and CANL physical bus.
-   **CAN termination:** Use 120Ω termination at the two physical ends
    of the CAN bus.
-   **LoRa supply:** The SX1278 / Ra-02 requires a suitable regulated
    3.3V supply. Do not power it from an unsuitable supply or apply 5V
    logic directly.
-   **LoRa antenna:** Connect an appropriate 433 MHz antenna before
    transmitting.
-   **ESP32 SPI buses:** Keep the MCP2515 and LoRa SPI chip-select lines
    separate. Initialize and use the LoRa HSPI object consistently with
    the LoRa library.
-   **Radio regulations:** Ensure the selected frequency and transmit
    power comply with the radio regulations applicable to the deployment
    location.
-   **Communication range:** Actual range depends on antennas,
    installation height, obstacles, interference, and environmental
    conditions.

## Author

**Shastha Chandru S**

Embedded Systems \| STM32 \| ESP32 \| CAN Bus \| LoRa

## License

This project is intended for educational and learning purposes. You may
study, modify, and extend the implementation. Add a specific open-source
license file if you intend to formally grant reuse, modification, and
distribution rights.
<img width="1600" height="719" alt="image" src="https://github.com/user-attachments/assets/50bbe523-9278-4ca6-9fb6-8d5a431875d6" />
<img width="1600" height="719" alt="image" src="https://github.com/user-attachments/assets/0e69b1cb-42a0-4326-a244-1758bdd5c177" />
<img width="719" height="1600" alt="components_lora" src="https://github.com/user-attachments/assets/a6622765-6e54-4112-a7a6-428f2d2f931e" />

<img width="719" height="1600" alt="image" src="https://github.com/user-attachments/assets/74add487-190c-41fc-aae8-50cf32a4e73e" />
