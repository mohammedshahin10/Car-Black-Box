# Pending Tasks - CAR BLACK BOX

Only unfinished work is listed here. No hardware test results are currently recorded in the repository.

## Hardware and Bring-up

- [ ] Identify and document the development board, final/custom PCB, final IC/package, display part, keypad, analog speed source, power circuitry, and programmer/debugger.
- [ ] Confirm the physical MCU pin corresponding to ADC channel 4 and document the analog input circuit and calibration.
- [ ] Confirm I2C pull-ups, electrical levels, DS1307 backup arrangement, and AT24C04 wiring.

## Peripheral Testing

- [ ] Run and record an LCD initialization/output test.
- [ ] Run and record a keypad scan and one-event-per-press test, including debounce behavior.
- [ ] Run and record ADC channel 4 scaling tests using known input values.
- [ ] Run and record DS1307 read, set-time, 12/24-hour behavior, and timestamp tests.
- [ ] Run and record AT24C04 write/read tests, including address range and write-cycle behavior.
- [ ] Run and record UART download using a documented PC terminal and serial configuration.

## Firmware and Behavior

- [ ] Confirm the project builds cleanly with the configured MPLAB X/XC8 toolchain.
- [ ] Verify password entry, wrong-password attempt count, five-attempt lock, and reset recovery.
- [ ] Verify dashboard, menu navigation, log viewing, log clearing, time setting, and download transitions.
- [ ] Decide and document whether `clear_log()` should erase stored EEPROM records or only reset the in-RAM index.
- [ ] Decide and document whether log count/index must survive reset; implement persistence if required.
- [ ] Review RTC hour-mode consistency between initialization and time-setting behavior.
- [ ] Review AT24C04 page handling and replace fixed delays with write-completion polling if required by the hardware.
- [ ] Remove or justify unused internal EEPROM interfaces and unused declarations in `black_box.h` if they are not part of the intended design.

## Integration and Release

- [ ] Run a full hardware integration test from dashboard through event logging, view, download, clear, and time setting.
- [ ] Perform long-duration and reset/power-cycle testing.
- [ ] Record actual results, issues, resolutions, and next steps in `PROGRESS.md`.
- [ ] Update acceptance status and README current status after verification.
