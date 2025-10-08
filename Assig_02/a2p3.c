/*
    Part of the Real-Time Embedded Systems course at Halmstad University
    Copyright (c) 2017, Sebastian Kunze <sebastian.kunze@hh.se>
    All rights reserved.
*/
/*
 * Modified by Wagner Morais on Aug 2023.
*/

#include <stdio.h>
#include <stdlib.h>
#include "expstruct.h"
#include "led.h"
#include "rpi-systimer.h"
#include "piface.h"

#define LINE 32


int main()
{
	
	char str[LINE];
    led_init();
	piface_init();
	piface_clear();
	
	piface_puts("DT8025 - A2P3 ");
	RPI_WaitMicroSeconds(2000000);	

    int n=1;
    for (n = 1; n <= 20; n++) {
        ExpStruct* value = iexp(n);
        piface_clear();
        if (value) {
            sprintf(str, "%d: %d.%02d", n, value->expInt, value->expFraction);
            piface_puts(str);
        } else {
            piface_puts("Error");
        }
        if(n==20){
            n=1;
        }
        

    }return 0;
}
