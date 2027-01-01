# CAR BLACK BOX

## Short Description

`CAR BLACK BOX` is an embedded vehicle-monitoring firmware project. It displays time, an ADC-derived speed value, and a simulated gear/event value on a character LCD. Gear changes and the collision event are recorded with a timestamp in external EEPROM. A password-protected menu allows logs to be viewed, cleared, downloaded over UART, or used to set the RTC time.

The firmware targets a PIC18F4580 and is organized as an MPLAB X/XC8 C project.

## Hardware Description

### Confirmed from the repository

- MCU: Microchip PIC18F4580.
- Character LCD (CLCD): 8-bit data bus on `PORTD`; control on `RC0`-`RC2`.
- Matrix keypad: three row lines on `RB5`-`RB7` and four column lines on `RB1`-`RB4`.
- RTC: DS1307 over I2C.
- External log memory: AT24C04 over I2C.
- Analog input: ADC channel 4, converted to a displayed value from 00 to 99.
- Serial interface: asynchronous UART on `RC6`/`RC7`, configured in code for 9600 baud.

### Testing/prototyping and final hardware

The repository does not identify a development board, final/custom PCB, final IC package, display part number, sensor part number, power circuitry, programmer/debugger, or storage hardware beyond the AT24C04. These details are `TBD`.

## Pin Configuration

| MCU pin/port | Peripheral/function | Pin description | Usage/notes |
|---|---|---|---|
| `RB1`-`RB4` | Matrix keypad columns | Inputs | `COL1`-`COL4`; active-low scan in code |
| `RB5`-`RB7` | Matrix keypad rows | Outputs | `RW1`-`RW3`; one row is driven low during scanning |
| `RC0` | CLCD `R/W` | Output | LCD read/write control |
| `RC1` | CLCD `RS` | Output | LCD register-select control |
| `RC2` | CLCD `EN` | Output | LCD enable pulse |
| `RC3` | I2C `SCL` | I2C clock | PIC MSSP I2C master pin |
| `RC4` | I2C `SDA` | I2C data | PIC MSSP I2C master pin |
| `RC6` | UART TX | Output | Serial log transmission |
| `RC7` | UART RX | Input | UART receiver enabled; no application receive path is used |
| `RD0`-`RD7` | CLCD data bus | Output/data bus | 8-bit LCD interface; `RD7` is temporarily read as the LCD busy flag |
| ADC channel 4 | Speed input | Analog input | Physical MCU pin is `TBD`; code calls `read_adc(CHANNEL4)` |

## Project Flow

1. Startup initializes the LCD, ADC, I2C, DS1307, keypad, and UART, then selects the dashboard state.
2. The main loop reads a keypad edge event and handles exit, dashboard/menu toggle, and the current state.
3. The dashboard reads and formats the RTC time, reads ADC channel 4 and scales it to `00`-`99`, and updates the gear display.
4. A gear change or collision selection stores time, gear, and speed as a 10-byte record in AT24C04. Up to ten records are addressed by the current in-RAM log counter.
5. The password screen accepts eight binary choices (`SW1`=`0`, `SW2`=`1`). A matching password enters the menu; five failed attempts lock the firmware until reset.
6. The menu supports viewing logs on the LCD, clearing the in-RAM log count, setting DS1307 time, and sending logs over UART.

## Logic / Working Principle

Keypad events drive a small application state machine. `SW1` and `SW2` increment/decrement the simulated gear or menu values; `SW3` selects the collision event or advances the time field; `SW10` toggles dashboard/password access; `SW11` confirms; and `SW12` exits to the menu. The current gear is compared with the previous gear, and a change triggers a timestamped EEPROM record. The code uses blocking waits for ADC conversion, I2C bus completion, EEPROM write delays, UART transmission, and selected LCD/password UI delays. No interrupt service routine is present in the tracked source.

## Current Status

Firmware implementation is present and the repository contains MPLAB X build output, but hardware test results and end-to-end integration evidence are not recorded. Status: **implementation present; verification pending**.

## Project Files

- `BLACK_BOX.X/`: MPLAB X project and firmware sources.
- `CAR BLACK BOX.pdf`: supplied project reference document; its detailed contents are not represented as a machine-readable source in the repository.
- `REQUIREMENTS.md`: detailed technical reference and test requirements.
- `AGENT.md`: development rules for future changes.
- `PENDING_TASKS.md`: unfinished work only.
- `PROGRESS.md`: chronological project history.
