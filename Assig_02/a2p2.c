/*
    Part of the Real-Time Embedded Systems course at Halmstad University
    Copyright (c) 2017, Sebastian Kunze <sebastian.kunze@hh.se>
    All rights reserved.
	Wagner de Morais (Wagner.deMorais@hh.se)
*/

#include <stdio.h>
#include "expstruct.h"
#include "piface.h"

#define LINE 32

int main()
{
	
	char str[LINE];
	piface_init();
	piface_clear();
	
	piface_puts("DT8025 - A2P2");
	RPI_WaitMicroSeconds(2000000);	
    piface_clear();

    for (int n = 1; n <= 20; n++) {
        ExpStruct* value = iexp(n);
        if (value) {
            sprintf(str, "%d: %d.%02d", n, value->expInt, value->expFraction);
            piface_puts(str);
            free(value);
        } else {
            piface_puts("Error");
        }
        RPI_WaitMicroSeconds(3000000); // 3 second delay for visibility
        piface_clear();
    }

    return 0;
}

