#include <stdio.h>
#include "lib/uart.h"
#include "lib/iregister.h"
#include <stdlib.h>

#define LINE 80
// Function to get a string from UART until newline or carriage return
void uart_gets(char *buffer) {
    int i = 0;
    char c;
    while (1){
        c = uart_getc();
        if (c == '\n' || c == '\r') {
			buffer[i] = '\0';
            break;
        }
        buffer[i++] = c;
    }
    buffer[i] = '\0';
}

int main()
{
	iRegister r;
	char str[LINE];
	int inumber, inibble, ibit, ishift = 0;
	// Using the uart
	// First, initialize and clear the channel
	uart_init();
	uart_clear();

    uart_puts("Starting Assignment 1 Part 1\r\n");
	
	// Now, we can use the uart functions to send and receive data
	// Enter your name
	uart_puts("Enter your name: ");
	uart_gets(str);
	uart_puts(" ");
	uart_puts("\r\nWelcome: ");
	uart_puts(str);
	uart_puts("\r\n");

	// Enter integer number
	uart_puts("Enter a integer number (32 bit): ");
	uart_gets(str);
	inumber = atoi(str);
	uart_puts(" ");
    uart_print_int(inumber);
    uart_puts("\r\n");
	
	// Enter bit position
	uart_puts("\r\nEnter the bit position (0<=bit<=31) : ");
	uart_gets(str);
	ibit = atoi(str);
    uart_puts(" ");
    uart_print_int(ibit);
    uart_puts("\r\n");
	
	// Enter nibble position
	uart_puts("\r\nEnter the nibble position (0<=bit<=7) : ");
	uart_puts(" ");
	uart_gets(str);
	inibble = atoi(str);
	uart_print_int(inibble);
	uart_puts("\r\n");

	// Enter number of bits to shift amount
	uart_puts("\r\nEnter the number of bits to shift (1<=bit<=31) :");
	uart_gets(str);
	uart_puts(" ");
	ishift = atoi(str);
	uart_print_int(ishift);
	uart_puts("\r\n");

	// Display entered number in binary
	uart_puts("\r\nYou Entered number ");
	uart_print_int(inumber);
	uart_puts(" ");
	char binstr[33];
	assignRegister(inumber, &r);
	reg2str(&r, binstr);
	uart_puts(binstr);
	uart_puts("\r\n");

	// setAll
	assignRegister(0xFFFFFFFF, &r);
	reg2str(&r, binstr);
	uart_puts("setAll(&r) returned -1 (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// resetAll
	assignRegister(0x00000000, &r);
	reg2str(&r, binstr);
	uart_puts("resetAll(&r) returned 0 (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// setBit
	assignRegister(inumber, &r);
	setBit(ibit, &r);
	reg2str(&r, binstr);
	uart_puts("setBit (");
	uart_print_int(ibit);
	uart_puts(", &r) returned ");
	uart_print_int(r.content);
	uart_puts(" (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// getBit
	int bitval = getBit(ibit, &r);
	uart_puts("getBit (");
	uart_print_int(ibit);
	uart_puts(", &r) returned ");
	uart_print_int(bitval);
	uart_puts("\r\n");

	// resetBit
	resetBit(ibit, &r);
	reg2str(&r, binstr);
	uart_puts("resetBit (");
	uart_print_int(ibit);
	uart_puts(", &r) returned ");
	uart_print_int(r.content);
	uart_puts(" (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// assignNibble
	setNibble(inibble, 1, &r);
	reg2str(&r, binstr);
	uart_puts("assignNibble (");
	uart_print_int(inibble);
	uart_puts(", 1, &r) returned ");
	uart_print_int(r.content);
	uart_puts(" (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// getNibble
	int nibval = getNibble(inibble, &r);
	uart_puts("getNibble (");
	uart_print_int(inibble);
	uart_puts(", &r) returned ");
	uart_print_int(nibval);
	uart_puts(" (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// shiftRight
	shiftRight(ishift, &r);
	reg2str(&r, binstr);
	uart_puts("shiftRight (");
	uart_print_int(ishift);
	uart_puts(", &r) returned ");
	uart_print_int(r.content);
	uart_puts(" (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	// shiftLeft
	shiftLeft(ishift, &r);
	reg2str(&r, binstr);
	uart_puts("shiftLeft (");
	uart_print_int(ishift);
	uart_puts(", &r) returned ");
	uart_print_int(r.content);
	uart_puts(" (");
	uart_puts(binstr);
	uart_puts(")\r\n");

	while(1);
	
}