#include <stdlib.h>
#include <stdio.h>
#include "iregister.h"


void resetAll(iRegister *r) {
    // pre-condition
    if (r == NULL) {
       fprintf(stderr, "Error: A NULL pointer was given to resetAll\n");
        return;
    }
    //post-condition reset all bits to 0
    r->content = 0;
}

void setBit(int i, iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to setBit\n");
        return;
    }
    // pre-condition set bit between 0 and 31
    if (i < 0 || i > 31) {
        fprintf(stderr, "Error: Invalid bit\n");
        return;
    }
    // post-condition a bit is set
    r->content |= (1 << i);
}
void setAll(iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to setAll\n");
        return;
    }
    // post-condition set all bits to 1
    r->content = 0xFFFFFFFF;
}

int getBit(int i, iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to getBit\n");
        return -1;
    }
    // pre-condition get bit between 0 and 31
    if (i < 0 || i > 31) {
        fprintf(stderr, "Error: Invalid bit\n");
        return -1;
    }
    // post-condition get the bit
    return (r->content & (1 << i)) ? 1 : 0;
}

void assignNibble(int pos, int value, iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to assignNibble\n");
        return;
    }
    // pre-condition check nibble position
    if (pos < 0 || pos > 7) {
        fprintf(stderr, "Error: Invalid nibble position\n");
        return;
    }
    // pre-condition check nibble value
    if (value < 0 || value > 0xF) {
        fprintf(stderr, "Error: Invalid nibble value\n");
        return;
    }
    // post-condition assign the nibble
    int shift = pos * 4;
    r->content &= ~(0xF << shift);
    r->content |= ((value & 0xF) << shift);
}

int getNibble(int pos, iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to getNibble\n");
        return -1;
    }
    // pre-condition check nibble position
    if (pos < 0 || pos > 7) {
        fprintf(stderr, "Error: Invalid nibble position\n");
        return -1;
    }
    // post-condition get the nibble
    int shift = pos * 4;
    return (r->content >> shift) & 0xF;
}

char *reg2str(iRegister r) {
    //pre-condition
    static char str[33];
    for (int i = 0; i < 32; i++) {
        str[i] = (r.content & (1 << (31 - i))) ? '1' : '0';
    }
    // post-condition the string is null-terminated
    str[32] = '\0';
    return str;
}

void shiftRight(int n, iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to shiftRight\n");
        return;
    }
    // pre-condition check shift amount
    if (n < 0 || n > 31) {
        fprintf(stderr, "Error: Invalid shift amount\n");
        return;
    }
    // post-condition shift right
    r->content = (unsigned int)r->content >> n;
}

void shiftLeft(int n, iRegister *r) {
    // pre-condition
    if (r == NULL) {
        fprintf(stderr, "Error: A NULL pointer was given to shiftLeft\n");
        return;
    }
    // pre-condition check shift amount
    if (n < 0 || n > 31) {
        fprintf(stderr, "Error: Invalid shift amount\n");
        return;
    }
    // post-condition shift left
    r->content = r->content << n;
}

void resetBit(int i, iRegister *r)
{
	// pre-condition
	if(r == NULL)
	{
		fprintf(stderr, "Error: A NULL pointer was given to resetBit\n");
		return;
	}
	// pre-condition
	if( i < 0 || i > 31)
	{
		fprintf(stderr,"Error: Invalid bit\n");
		return;
	}

  	r->content &= ~(1 << i);

	// post-condition
	if((r->content & (1<<i)) != 0)
	{
		fprintf(stderr, "Error: Failed to reset Bit\n");
		return; 	
	}
}



