# CAN Sniffer R4
Arduino sketch for reading CAN bus traffic with an Arduino Uno R4 WiFi and an MCP2515 CAN bus module.

The sketch initializes the MCP2515, listens for CAN frames, and prints each received frame to the Serial Monitor as comma-separated values.

## Hardware
- Arduino Uno R4 WiFi
- MCP2515 CAN bus module
- Jumper wires
- OBD2 breakout cable

## Wiring
| MCP2515 | Arduino Uno R4 WiFi |
| ------- | ------------------- |
| VCC     | 5V                  |
| GND     | GND                 |
| CS      | D10                 |
| SO      | D12                 |
| SI      | D11                 |
| SCK     | D13                 |
| INT     | D2                  |

## Arduino Libraries
Install these libraries in the Arduino IDE:

- `MCP_CAN_lib` by Cory J. Fowler

## Sketch Settings
The sketch currently uses:

- Serial baud rate: `115200`
- CAN speed: `500 kbps`
- MCP2515 oscillator: `8 MHz`
- MCP2515 CS pin: `D10`

## Upload
1. Open `sketch/sketch.ino` in the Arduino IDE.
2. Select the Arduino Uno R4 WiFi board and the correct port.
3. Install the required libraries.
4. Upload the sketch.
5. Open the Serial Monitor at `115200` baud.

When startup succeeds, the Serial Monitor prints:

```text
CAN Sniffer Ready
```

Received CAN frames are printed in this format:

```text
millis,id,length,byte0,byte1,...
```

Example:

```text
12345,7E8,8,02,41,0C,1A,F8,00,00,00
```

## Troubleshooting
If the Serial Monitor repeatedly prints:

```text
CAN init failed...
```

check these first:
- The MCP2515 module has power and ground.
- The SPI wiring matches the table above.
- The `CS` wire is connected to `D10`.
- The MCP2515 oscillator setting matches your module, usually `8 MHz` or `16 MHz`.
- The CAN bus has proper termination.
- CAN-H and CAN-L are connected the right way around.

## Notes
- This sketch only listens and prints received frames.
