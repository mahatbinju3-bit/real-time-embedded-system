/*
    Part of the Real-Time Embedded Systems course at Halmstad University
    Copyright (c) 2017, Sebastian Kunze <sebastian.kunze@hh.se>
    All rights reserved.
 */
/*
 * Modified by Wagner Morais on Aug 2022.
 */
 
#ifndef _EXPSTRUCT_H
#define _EXPSTRUCT_H

/**iexp(int) is a function that takes integer input and ExpStruct pointer holds
 *  the value of integer part of (expInt) and a fractional part (expFraction) of the computed value.
 */
struct expStruct {
	int expInt;
	int expFraction;
};

typedef struct expStruct ExpStruct;
/**
 * @brief To get the approximation of the exponential function e^x using the Taylor series expansion.
 *
 * Pre-conditions:
 *   - Input x must be an integer in the range 0 ≤ x ≤ 20.
 *
 * Post-conditions:
 *   - Returns a pointer to an ExpStruct containing:
 *       - expInt: Integer part of the result.
 *       - expFraction: Fractional part (two digits after the decimal point, i.e., value in [0,99]).
 *   - The result is expected to achieve two decimal places of accuracy (≈0.01).
 *   - Returns NULL if input is out of range or on allocation failure.
 *
 * @param x The exponent (integer, 0 ≤ x ≤ 20).
 * @return Pointer to ExpStruct with the result, or NULL on error.
 */
ExpStruct *iexp (int);

#endif