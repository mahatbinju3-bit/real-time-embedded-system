#include "led.h"
#include "rpi-systimer.h"
#include <stdint.h>
#include <stddef.h>

// GPIO base address for Raspberry Pi 3
#define GPIO_BASE   0x3F200000

// GPIO registers
#define GPFSEL0     (GPIO_BASE + 0x00)  // Function Select 0
#define GPFSEL1     (GPIO_BASE + 0x04)  // Function Select 1
#define GPFSEL2     (GPIO_BASE + 0x08)  // Function Select 2
#define GPSET0      (GPIO_BASE + 0x1C)  // Pin Output Set 0
#define GPCLR0      (GPIO_BASE + 0x28)  // Pin Output Clear 0
#define GPLEV0      (GPIO_BASE + 0x34)  // Pin Level 0

// LED connected to GPIO 16 (pin 36)
#define LED_GPIO    16

// Static variable to track LED state
static int led_state = 0;  // 0 = off, 1 = on

// Utility functions for memory-mapped I/O
static inline void mmio_write(uint32_t reg, uint32_t data) {
    *(volatile uint32_t*)reg = data;
}

static inline uint32_t mmio_read(uint32_t reg) {
    return *(volatile uint32_t*)reg;
}

/**
 * Initialize the LED GPIO pin
 * Set GPIO 16 as output
 */
void led_init(void) {
    // Get current function select register
    uint32_t sel = mmio_read(GPFSEL1);
    
    // Clear bits for GPIO 16 (bits 18-20)
    sel &= ~(7 << 18);
    
    // Set GPIO 16 to output (001)
    sel |= (1 << 18);
    
    // Write back to register
    mmio_write(GPFSEL1, sel);
    
    // Initialize LED to off state
    led_off();
}

/**
 * Turn the LED on
 * Set GPIO 16 high
 */
void led_on(void) {
    // Set bit 16 in GPIO Set register
    mmio_write(GPSET0, 1 << LED_GPIO);
    led_state = 1;
}

/**
 * Turn the LED off
 * Set GPIO 16 low
 */
void led_off(void) {
    // Set bit 16 in GPIO Clear register
    mmio_write(GPCLR0, 1 << LED_GPIO);
    led_state = 0;
}

/**
 * Toggle the LED state
 * If LED is on, turn it off; if off, turn it on
 */
void led_toggle(void) {
    if (led_state) {
        led_off();
    } else {
        led_on();
    }
}

/**
 * Make the LED blink once
 * Turn on, wait 0.5s, turn off, wait 0.5s
 */
void led_blink(void) {
    // Turn LED on
    led_on();
    
    // Wait 0.5 seconds (500,000 microseconds)
    RPI_WaitMicroSeconds(500000);
    
    // Turn LED off
    led_off();
    
    // Wait 0.5 seconds
    RPI_WaitMicroSeconds(500000);
}

/**
 * Get the current LED state
 * @return 1 if LED is on, 0 if LED is off
 */
int led_get_state(void) {
    return led_state;
}

