/*
    Part of the Real-Time Embedded Systems course at Halmstad University
    Copyright (c) 2017, Sebastian Kunze <sebastian.kunze@hh.se>
    All rights reserved.
 */
/*
 * Modified by Wagner Morais on Aug 2022.
 */
#include <stddef.h>
#include <stdlib.h>
#include "expstruct.h"
#include "rpi-systimer.h"
#include <stdio.h>
#include <math.h>
#include "led.h"

#define MAX_TERMS 100
#define e 0.001

static int counter = 0;

ExpStruct *iexp(int x) {
    if (x < 0 || x > 20)
        return NULL;

    double sum = 1.0;  // first term
    double term = 1.0;
    int n = 1;
    
    
    while (n < MAX_TERMS) {
        term *= (double)x / n;
        sum += term;
        if (term < e) // loop wiil end once it reaches the threshold value
            break;
        n++;

        if(counter%6 ==0){
           led_toggle();
        }
        counter++;
        
    }

    ExpStruct *result = (ExpStruct *)malloc(sizeof(ExpStruct));

    result->expInt = (int)sum; // stores integer part 
    result->expFraction = (int)((sum - (result->expInt))* 100 + 0.5);//stores fraction part
    //also here 0.5 is used for rounding to the nearest integer value
    return result;
}

