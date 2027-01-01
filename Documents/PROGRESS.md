# Progress - CAR BLACK BOX

This file is the chronological project history. Only activities evidenced by repository files are recorded; absent dates and test outcomes remain `TBD`.

## 2026-02-18

### UART Driver Added

- Source: `BLACK_BOX.X/uart.c` and `uart.h`.
- Implemented asynchronous 8-bit UART initialization using `RC6` as TX and `RC7` as RX.
- Source configures `SPBRG = 129` and comments the baud rate as 9600 with the 20 MHz clock assumption.
- Added blocking character, string, and receive helpers.
- Hardware test result: `TBD`.

## 2026-03-14

### Core Peripheral Drivers and Application Structure Added

- Added project-local drivers for ADC, character LCD, I2C, internal EEPROM, RTC, external AT24C04 EEPROM, and matrix keypad.
- Added `black_box.c/.h` state-driven application functions for dashboard, menu, log storage/view/download/clear, and time setting.
- Added the PIC18F4580 application state enumeration and initialization sequence in `main.c`.
- Hardware used: `TBD`.
- Test result: `TBD`.

## 2026-03-17

### UART Integrated with Log Download

- `black_box.c` uses UART string output to download stored logs.
- The download includes a header and formatted time/event/speed records.
- Hardware test result: `TBD`.

## 2026-03-31

### Project Description Recorded

- `BLACK_BOX.X/Documentation.h` records the project name, author field, date, and intended behavior: live LCD monitoring of time, speed, and gear; event logging; LCD review/clear; RTC time setting; and UART download.
- The description identifies the keypad as the gear simulation input, ADC as the speed source, DS1307 as the RTC, and external EEPROM as log storage.
- Hardware test result: `TBD`.

## 2026-09-06

### Repository Documentation Baseline Created

- Created the five required repository documents: `README.md`, `REQUIREMENTS.md`, `AGENT.md`, `PENDING_TASKS.md`, and `PROGRESS.md`.
- Documented only hardware, pin mappings, software behavior, toolchain settings, and source structure confirmed by the repository.
- Marked development-board details, final PCB details, physical ADC pin, hardware test results, and other unavailable information as `TBD` or `PENDING`.
- Current status: firmware implementation is present; independent build and hardware verification are pending.
- Next step: identify the actual target hardware and execute the pending peripheral tests.
