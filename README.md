# Multi-Pattern Blinker (STM32 NUCLEO-F446RE)

Firmware that cycles through multiple LED blink patterns on the **NUCLEO-F446RE** using:
- **State machines**
- **Button debouncing**
- **Edge detection** (detect press moment, not continuous hold)
- **Polling** (simple embedded control approach)
- **Atomic GPIO output** using **BSRR**

## Behaviour (Mode Cycling)
The onboard button (PC13) is used as a **mode switch**:

- Default → **Slow blink** (1s ON / 1s OFF)
- Press button once → **Fast blink** (200ms ON / 200ms OFF)
- Press again → **Heartbeat** (double pulse like a heart)
- Press again → **SOS** (Morse code)
- Press again → back to **Slow blink**

> The state changes only on a **new press edge** (thanks to debouncing + edge detection).

## Hardware
- STM32 **NUCLEO-F446RE** board only
- USB cable

## Pins
| Function | Pin |
|----------|-----|
| LED | **PA5** |
| Button | **PC13** |

## What You Learn (Key Concepts)
- **State machine concept** (mode-based control)
- **Debouncing** (wait and confirm after a press)
- **Edge detection** (pressed transition triggers state change)
- Modular pattern functions (`pattern_slow`, `pattern_fast`, `pattern_heartbeat`, `pattern_sos`)
- Direct register-level GPIO + RCC clock enable

## Code Location
- `src/main.c` — full implementation

## Build & Flash (STM32CubeIDE)
1. Open STM32CubeIDE
2. Create/import a project for **NUCLEO-F446RE**
3. Replace `Core/Src/main.c` with `src/main.c`
4. **Build** (expect 0 errors / 0 warnings)
5. **Run** and flash to the board
6. Press the onboard button to cycle patterns

## Notes
This project uses a simple `delay_ms()` loop (approximate). Exact timing depends on system clock configuration and compiler optimization.
