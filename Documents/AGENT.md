# Development Rules - CAR BLACK BOX

This file defines the rules for an AI coding agent or developer modifying the PIC18F4580 firmware.

## General Development Rules

### Do

- Keep code readable, understandable, and consistent with the existing MPLAB X project structure.
- Preserve working behavior and minimize unrelated changes.
- Use meaningful names, centralized hardware definitions, and easy-to-find configuration values.
- Keep peripheral initialization organized and separate hardware access from application logic where practical.
- Use macros or helper functions when they improve readability and configuration.
- Keep comments short and focused on intent or non-obvious reasoning.
- Check pin assignments before modifying peripheral code.
- Consider interrupt, timing, memory, and hardware implications before changing related code.
- Validate changes against the PIC18F4580 configuration and existing interfaces.
- Keep this documentation synchronized with implementation changes.
- Update `PROGRESS.md` when work is completed and `PENDING_TASKS.md` whenever task status changes.
- Add new libraries/dependencies to `REQUIREMENTS.md`.
- Prefer project-level wrappers around external libraries.
- Preserve third-party library source unless a modification is genuinely required and documented.

### Do not

- Do not invent or assume pin mappings, hardware behavior, test results, library versions, or compatibility.
- Do not change unrelated code or silently change hardware behavior.
- Do not scatter pin definitions or hard-code configuration values unnecessarily.
- Do not add unused variables, functions, macros, libraries, or excessive comments.
- Do not duplicate functionality already provided by a library.
- Do not modify third-party libraries unless absolutely necessary.
- Do not remove working functionality without documenting why.
- Do not ignore compiler warnings without justification.
- Do not add complex or deeply nested abstractions without a clear benefit.

## Embedded/Firmware Rules

- Keep interrupt handlers short; avoid blocking operations inside interrupts. There is currently no ISR in the application.
- Avoid unnecessary dynamic allocation and consider stack, RAM, flash, and timing impact.
- Avoid long blocking delays when an event/timer design can meet the requirement, but preserve required device timing.
- Protect data shared between interrupt and main contexts if interrupts are introduced.
- Verify the clock configuration before calculating UART baud rates, timer values, or PWM frequencies.
- Verify GPIO modes and alternate peripheral functions before changing them.
- Keep I2C, UART, LCD, ADC, RTC, EEPROM, and keypad access within their driver boundaries where practical.
- Treat the current polling behavior as intentional until a replacement is tested.

## Library Rules

1. Prefer a project wrapper over direct application dependence on library-specific APIs.
2. Keep application code independent of library implementation where practical.
3. Do not modify library source without recording the reason and exact change in `REQUIREMENTS.md` and `PROGRESS.md`.
4. Do not duplicate existing library functionality.

## Documentation Rules

Whenever implementation changes:

- Update relevant README behavior and status.
- Update pin tables when assignments change.
- Update library/dependency information when dependencies change.
- Update requirements when behavior or acceptance criteria change.
- Move completed work out of `PENDING_TASKS.md` and record it chronologically in `PROGRESS.md`.
- Keep source and all five repository documentation files consistent.

## Change Validation Checklist

- [ ] Confirm the change matches the PIC18F4580 pin and peripheral configuration.
- [ ] Check for compiler warnings and explain any unavoidable warning.
- [ ] Test the affected peripheral independently where hardware is available.
- [ ] Check interactions with the state machine and keypad event semantics.
- [ ] Review timing, blocking behavior, and shared-state implications.
- [ ] Update the five documentation files when applicable.
