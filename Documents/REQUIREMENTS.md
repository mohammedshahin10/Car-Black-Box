# Requirements - CAR BLACK BOX

## Project Overview

The system is intended to act as a small vehicle black box. It monitors a time source, an analog speed input, and a keypad-controlled gear/event value; shows live values on a character LCD; and records selected events in external EEPROM for later review or UART download.

The implementation currently present is a PIC18F4580 firmware application with a polling main loop and state-based UI.

## Scope

### Included

- PIC18F4580 firmware.
- LCD dashboard and menu UI.
- Matrix-keypad input and edge detection.
- ADC channel 4 speed-value conversion and display.
- DS1307 time read/write support over I2C.
- AT24C04 log read/write support over I2C.
- UART log download support.
- Eight-character binary password gate and five-attempt lock behavior.

### Not confirmed / outside the documented implementation

- A production vehicle sensor interface.
- Physical collision sensor hardware.
- Persistent log-count/index recovery after reset.
- A final PCB, enclosure, power design, or vehicle installation.
- Automated tests or recorded bench-test results.

## Hardware Requirements

| Item | Confirmed requirement/implementation | Status |
|---|---|---|
| MCU | PIC18F4580 | Configured in MPLAB project |
| Clock | Firmware delay frequency is defined as 20 MHz | Configuration source/oscillator hardware: `TBD` |
| LCD | 8-bit character LCD interface | Implemented in `clcd.c` |
| Keypad | 3-row x 4-column matrix wiring used by scan code | Implemented; keypad part number `TBD` |
| RTC | DS1307 on I2C, 12-hour mode set during initialization | Implemented; battery-backup details `TBD` |
| External memory | AT24C04 on I2C | Implemented; exact hardware wiring/pull-ups `TBD` |
| Analog input | ADC channel 4 used as speed source | Implemented; sensor/scaling validation `TBD` |
| UART host | PC/terminal is implied for log download | Terminal/tool and cable/level-shifter details `TBD` |
| Development board | `TBD` | Not identified in source/configuration |
| Final PCB/package | `TBD` | Not identified in source/configuration |
| Power | `TBD` | Not identified in source/configuration |

## Pin Requirements

| MCU pin | Peripheral | Signal name | Direction | Description | Active level | Notes |
|---|---|---|---|---|---|---|
| `RB1` | Keypad | `COL1` | Input | Keypad column 1 | Low when selected key is pressed | `PORTB` pull-ups are enabled by `RBPU = 0` |
| `RB2` | Keypad | `COL2` | Input | Keypad column 2 | Low when pressed |  |
| `RB3` | Keypad | `COL3` | Input | Keypad column 3 | Low when pressed |  |
| `RB4` | Keypad | `COL4` | Input | Keypad column 4 | Low when pressed |  |
| `RB5` | Keypad | `RW1` | Output | Keypad row 1 | Driven low during scan |  |
| `RB6` | Keypad | `RW2` | Output | Keypad row 2 | Driven low during scan |  |
| `RB7` | Keypad | `RW3` | Output | Keypad row 3 | Driven low during scan |  |
| `RC0` | LCD | `R/W` | Output | LCD read/write control | Low for write |  |
| `RC1` | LCD | `RS` | Output | LCD register select | Code-defined command/data |  |
| `RC2` | LCD | `EN` | Output | LCD enable pulse | High pulse |  |
| `RC3` | I2C | `SCL` | I/O | MSSP I2C clock | Bus-defined | Configured as input/open-drain bus behavior |
| `RC4` | I2C | `SDA` | I/O | MSSP I2C data | Bus-defined | Configured as input/open-drain bus behavior |
| `RC6` | UART | `TX` | Output | UART transmit | UART-defined | Asynchronous, 8-bit, no parity in code |
| `RC7` | UART | `RX` | Input | UART receive | UART-defined | Receiver enabled; not consumed by application logic |
| `RD0`-`RD7` | LCD | Data bus | Output/readback | LCD 8-bit data | Bus-defined | `RD7` is read for busy polling |
| ADC channel 4 | ADC | Speed input | Analog input | ADC source for displayed speed | Analog | Physical pin and sensor are `TBD` |

## Peripheral Requirements

### LCD / Display

- Use an 8-bit, two-line character LCD interface.
- Initialize the display, clear it, and disable the cursor during startup.
- Show dashboard text, time, gear/event, and two-digit speed.
- Use `RD7` busy-flag polling as implemented.

### Matrix Keypad / GPIO

- Scan rows `RB5`-`RB7` against columns `RB1`-`RB4`.
- Treat a pressed column as active low.
- Support edge-triggered reads in the main loop and level-triggered reads through the driver API.
- The source does not implement a time-based debounce algorithm; debounce adequacy is `TBD`.

Key meanings currently used by the application:

| Key | Meaning |
|---|---|
| `SW1` | Increase gear/menu value; password bit `0`; increase selected time field |
| `SW2` | Decrease gear/menu value; password bit `1`; decrease selected time field |
| `SW3` | Collision event; advance time field |
| `SW10` | Toggle dashboard/password screen |
| `SW11` | Enter/confirm; save time |
| `SW12` | Exit to main menu |

### ADC

- Configure right-justified results and use the configured 20 MHz clock assumption.
- Read `CHANNEL4`.
- Scale the 10-bit result (`0`-`1023`) to `0`-`99` using integer arithmetic.
- Display the result as two ASCII digits.
- Sensor calibration, physical units, and accuracy are `TBD`.

### I2C / RTC

- Use the PIC MSSP peripheral in I2C master mode.
- Use `RC3`/`RC4` for SCL/SDA.
- Access DS1307 registers for seconds, minutes, hours, and control.
- Initialization temporarily stops the clock, sets 12-hour mode and the control register, then restarts the clock.
- The UI edits hours, minutes, and seconds and writes BCD values back to the DS1307.

### I2C / AT24C04

- Use the same I2C driver for AT24C04 access.
- Each log record occupies 10 bytes: `HH`, `MM`, `SS`, two gear characters, and two speed characters.
- Records are written at `(count % 10) * 10`.
- The implementation inserts approximately 5 ms between byte writes.
- The current log count is RAM-only and is reset on firmware reset or `clear_log()`.
- AT24C04 page-boundary handling and write-completion polling are not implemented/documented and require verification.

### UART

- Configure asynchronous 8-bit UART with receiver and transmitter enabled.
- Use `RC6` as TX and `RC7` as RX.
- Source comments/configuration set `SPBRG = 129` for 9600 baud with the 20 MHz clock assumption.
- Download logs as human-readable text, beginning with `S TIME     EV SP`.
- Host terminal, line-ending expectations, and actual communication result are `TBD`.

## Software Requirements

- Startup order: LCD, ADC, I2C, DS1307, keypad, UART, then dashboard state.
- Keep application behavior in the state machine in `main.c` and `black_box.c`; keep peripheral access in the corresponding drivers.
- Use edge-triggered keypad reads in the main loop.
- Do not add interrupt-based behavior without documenting shared-data and timing implications; no ISR is currently present.
- Preserve the current menu states: dashboard, password, main menu, view log, set time, download log, and clear log.
- Preserve the current password behavior unless the requirement is explicitly changed: initial password is `00000000`, input is eight bits, five failures lock until reset.
- Validate EEPROM, RTC, LCD, ADC, keypad, and UART behavior independently before integration.

## Libraries Used

| Library/module | Purpose | Version/source | Used by | Notes |
|---|---|---|---|---|
| XC8 compiler headers (`xc.h`) | PIC register definitions and compiler support | XC8 version `3.10` in MPLAB configuration | All firmware modules | Toolchain configuration is in `BLACK_BOX.X/nbproject/configurations.xml` |
| `clcd.c/.h` | Character LCD driver | Project-local | `main.c`, `black_box.c` | 8-bit bus and busy polling |
| `adc.c/.h` | ADC initialization and reads | Project-local | `black_box.c` | Channel 4 is used for speed |
| `i2c.c/.h` | MSSP I2C transactions | Project-local | RTC and external EEPROM | Blocking transaction completion |
| `rtc.c/.h` | DS1307 register access | Project-local | `main.c`, `black_box.c` | DS1307 addresses are defined in header |
| `external_eeprom.c/.h` | AT24C04 byte access | Project-local | `black_box.c` | Uses I2C and fixed device addresses |
| `matrix_keypad.c/.h` | Key scan and edge/level reads | Project-local | `main.c`, `black_box.c` | Row/column mapping is centralized in header |
| `uart.c/.h` | UART initialization and blocking TX/RX | Project-local | `black_box.c` | Application currently uses TX helpers |
| `eeprom.c/.h` | PIC internal data EEPROM access | Project-local | Included by `main.c` but not used by current application flow | Confirm whether it should remain |

## Testing Requirements

Actual results are not recorded in the repository; all rows below are `PENDING` unless otherwise noted.

| Test | Objective | Setup/expected result | Status |
|---|---|---|---|
| Build | Compile the MPLAB X project for PIC18F4580 | XC8 3.10 build completes without warnings requiring justification and produces a valid image | PENDING |
| LCD | Verify initialization and output | Dashboard/menu text is legible and busy polling does not hang | PENDING |
| Keypad | Verify row/column scan and edge behavior | Each used key produces only one event per press | PENDING |
| ADC/speed | Verify channel 4 input and scaling | Known input range maps correctly to `00`-`99` | PENDING |
| RTC | Verify read, set, and time progression | Time displays and saved timestamps are correct | PENDING |
| AT24C04 | Verify log write/read | A gear/collision event can be read back with matching time, gear, and speed | PENDING |
| UART download | Verify PC transfer | Terminal receives the header and all available logs at the configured baud | PENDING |
| Password | Verify access control | Correct password enters menu; five failures lock until reset | PENDING |
| Clear logs | Verify clear behavior | UI reports no logs after clear; reset/persistence behavior is documented | PENDING |
| Integration | Verify complete flow | Dashboard -> event -> view/download/clear/set time works without hangs | PENDING |

## Dependencies

- MPLAB X project environment.
- Microchip XC8 compiler 3.10 as configured.
- PIC18Fxxxx device support pack version 1.3.36 as configured.
- PIC18F4580 target hardware.
- LCD, matrix keypad, DS1307, AT24C04, analog input source, and UART host hardware.
- Programmer/debugger and serial terminal: `TBD`.

## Constraints and Known Risks

- Firmware assumes a 20 MHz clock for delays and UART calculation; the oscillator hardware is not documented.
- I2C and UART functions block while waiting for completion.
- LCD writes use blocking busy polling.
- EEPROM records and log count are limited by the current addressing/count logic to ten in-RAM indexed records.
- `clear_log()` clears only the in-RAM count; it does not erase AT24C04 bytes.
- RTC initialization forces 12-hour mode, while time-setting code treats hours as a 24-hour range; this behavior requires verification.
- The collision event and gear are keypad-simulated; real sensor integration is not present.
- No interrupt-driven periodic task or low-power behavior is implemented.
- Physical pin for ADC channel 4, electrical levels, pull-ups, power rails, and final PCB constraints are `TBD`.

## Acceptance Criteria

The project/function is complete when:

- The configured project builds for PIC18F4580 with the documented toolchain.
- The LCD, keypad, ADC input, DS1307, AT24C04, and UART each pass their independent tests.
- Gear changes and collision events produce correct timestamped records.
- Logs can be viewed, downloaded, and cleared according to the documented behavior.
- Time can be set and subsequently displayed correctly.
- Password success, failed-attempt counting, and lock behavior are verified.
- Full integration testing passes on identified hardware, with any remaining limitations documented.
