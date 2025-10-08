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

#define MAX_TERMS 100
#define EPSILON 0.01

ExpStruct *iexp(int x) {
    //precondition for input value x
    if (x < 0 || x > 20)
        return NULL;

    double sum = 1.0; // First term is always 1
    double term = 1.0;
    int n = 1;
    // post condition for calculating e^x using Taylor series expansion
    while (n < MAX_TERMS) {
        term *= (double)x / n;
        sum += term;
        if (term < EPSILON)
            break;
        n++;

    }
    // post condition to allocate memory for the result.
ExpStruct *result = (ExpStruct *)malloc(sizeof(ExpStruct));
    if (!result)
        return NULL;

    result->expInt = (int)sum;
    result->expFraction = (int)((sum - result->expInt) * 100 + 0.5);
     /** 0.5 is used for rounding the fraction part, while removing  0.5 
      from the code the the output decimal value is affected
     **/
    return result;
}
