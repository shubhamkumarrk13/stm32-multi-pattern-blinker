#include <stdint.h>

// ═════════════════════════════════════════
// REGISTER ADDRESSES
// ═════════════════════════════════════════
#define RCC_AHB1ENR     (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER     (*(volatile uint32_t *)0x40020000)
#define GPIOA_BSRR      (*(volatile uint32_t *)0x40020018)
#define GPIOC_IDR       (*(volatile uint32_t *)0x40020810)

// ═════════════════════════════════════════
// MACROS
// ═════════════════════════════════════════
#define LED_ON()          (GPIOA_BSRR = (1 << 5))
#define LED_OFF()         (GPIOA_BSRR = (1 << 21))
#define BUTTON_PRESSED()  ((GPIOC_IDR & (1 << 13)) == 0)

// ═════════════════════════════════════════
// STATE DEFINITIONS
// ═════════════════════════════════════════
#define STATE_SLOW       0
#define STATE_FAST       1
#define STATE_HEARTBEAT  2
#define STATE_SOS        3
#define TOTAL_STATES     4

// ═════════════════════════════════════════
// GLOBAL VARIABLES
// ═════════════════════════════════════════
uint8_t current_state = STATE_SLOW;

// ═════════════════════════════════════════
// HELPER FUNCTIONS
// ═════════════════════════════════════════

// Simple delay in milliseconds (approximate)
void delay_ms(uint32_t ms) {
    volatile uint32_t count = ms * 4000;
    while (count--);
}

// Initialize hardware
void system_init(void) {
    // Enable clocks
    RCC_AHB1ENR |= (1 << 0);   // GPIOA (LED)
    RCC_AHB1ENR |= (1 << 2);   // GPIOC (Button)

    // Configure PA5 as Output
    GPIOA_MODER &= ~(3 << 10);
    GPIOA_MODER |=  (1 << 10);
}

// Check if button was JUST pressed (with debouncing)
// Returns 1 if newly pressed, 0 otherwise
uint8_t button_check(void) {
    static uint8_t last_state = 1;  // Button starts as not pressed
    uint8_t current = BUTTON_PRESSED() ? 0 : 1;  // 0 = pressed, 1 = released
    uint8_t pressed_now = 0;

    // Edge detection: was released (1), now pressed (0)
    if (last_state == 1 && current == 0) {
        delay_ms(20);  // Debounce delay
        // Confirm it's still pressed after debounce
        if (BUTTON_PRESSED()) {
            pressed_now = 1;
        }
    }

    last_state = current;
    return pressed_now;
}

// ═════════════════════════════════════════
// BLINK PATTERN FUNCTIONS
// ═════════════════════════════════════════

// Pattern 1: SLOW BLINK
// Returns 1 if button was pressed during pattern
uint8_t pattern_slow(void) {
    LED_ON();
    for (uint16_t i = 0; i < 100; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }

    LED_OFF();
    for (uint16_t i = 0; i < 100; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }
    return 0;
}

// Pattern 2: FAST BLINK
uint8_t pattern_fast(void) {
    LED_ON();
    for (uint16_t i = 0; i < 20; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }

    LED_OFF();
    for (uint16_t i = 0; i < 20; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }
    return 0;
}

// Pattern 3: HEARTBEAT (double-pulse like a heart)
uint8_t pattern_heartbeat(void) {
    // First pulse
    LED_ON();
    for (uint16_t i = 0; i < 10; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }
    LED_OFF();
    for (uint16_t i = 0; i < 10; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }

    // Second pulse (close to first)
    LED_ON();
    for (uint16_t i = 0; i < 10; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }
    LED_OFF();

    // Long pause (like rest between heartbeats)
    for (uint16_t i = 0; i < 80; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }
    return 0;
}

// Pattern 4: SOS in Morse code
// S = 3 dots, O = 3 dashes, S = 3 dots
// Dot = 100ms ON, Dash = 300ms ON
// Inter-element: 100ms OFF, Inter-letter: 300ms OFF
uint8_t pattern_sos(void) {
    // Three dots (S)
    for (uint8_t i = 0; i < 3; i++) {
        LED_ON();
        for (uint8_t j = 0; j < 10; j++) {
            delay_ms(10);
            if (button_check()) return 1;
        }
        LED_OFF();
        for (uint8_t j = 0; j < 10; j++) {
            delay_ms(10);
            if (button_check()) return 1;
        }
    }

    // Inter-letter pause
    for (uint8_t j = 0; j < 20; j++) {
        delay_ms(10);
        if (button_check()) return 1;
    }

    // Three dashes (O)
    for (uint8_t i = 0; i < 3; i++) {
        LED_ON();
        for (uint8_t j = 0; j < 30; j++) {
            delay_ms(10);
            if (button_check()) return 1;
        }
        LED_OFF();
        for (uint8_t j = 0; j < 10; j++) {
            delay_ms(10);
            if (button_check()) return 1;
        }
    }

    // Inter-letter pause
    for (uint8_t j = 0; j < 20; j++) {
        delay_ms(10);
        if (button_check()) return 1;
    }

    // Three dots (S)
    for (uint8_t i = 0; i < 3; i++) {
        LED_ON();
        for (uint8_t j = 0; j < 10; j++) {
            delay_ms(10);
            if (button_check()) return 1;
        }
        LED_OFF();
        for (uint8_t j = 0; j < 10; j++) {
            delay_ms(10);
            if (button_check()) return 1;
        }
    }

    // Long pause between SOS repetitions
    for (uint16_t i = 0; i < 100; i++) {
        delay_ms(10);
        if (button_check()) return 1;
    }
    return 0;
}

// ═════════════════════════════════════════
// MAIN PROGRAM
// ═════════════════════════════════════════
int main(void) {
    system_init();

    uint8_t button_was_pressed = 0;

    while (1) {
        // Run the current pattern
        switch (current_state) {
            case STATE_SLOW:
                button_was_pressed = pattern_slow();
                break;

            case STATE_FAST:
                button_was_pressed = pattern_fast();
                break;

            case STATE_HEARTBEAT:
                button_was_pressed = pattern_heartbeat();
                break;

            case STATE_SOS:
                button_was_pressed = pattern_sos();
                break;
        }

        // If button was pressed during pattern, change state
        if (button_was_pressed) {
            current_state++;
            if (current_state >= TOTAL_STATES) {
                current_state = STATE_SLOW;
            }
            LED_OFF();          // Clean transition
            delay_ms(200);      // Visible pause between modes
        }
    }
}
