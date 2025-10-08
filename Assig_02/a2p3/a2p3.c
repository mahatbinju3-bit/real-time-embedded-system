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
    ExpStruct *value;
    led_init();
	piface_init();
	piface_clear();
	
	piface_puts("DT8025 - A2P3 ");
	RPI_WaitMicroSeconds(2000000);	

    int x=1;
    for (x = 1; x <= 20; x++) {
        value = iexp(x);
        piface_clear();
        if (value) {
            sprintf(str, "%d: %d.%d\n", x, value->expInt, value->expFraction);
            piface_puts(str);
        } else {
            piface_puts("Error");
        }
        if(x>=20){
            x=1;
        }
        free(value);// while not using this i was getting garbage value in the output
    }  
    return 0;
}
