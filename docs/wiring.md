# Wiring / Onboard Connections

No external wiring is required (NUCLEO-F446RE onboard LED + onboard button).

| Function | Pin | Meaning |
|---------|-----|---------|
| LED | PA5 | Onboard green LED |
| Button | PC13 | Onboard blue user button |

## Active LOW button
The button is **active LOW**:
- Pressed  → logic `0`
- Released → logic `1`

So the code uses:
- `BUTTON_PRESSED()` → checks for `== 0`
