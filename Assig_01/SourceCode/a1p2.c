#include "led.h"
int main(void) {
    // Initialize the LED GPIO
    led_init();
    
    // Infinite loop to make LED blink continuously
    while (1) {
        led_blink();
    }
    
    return 0;
}
