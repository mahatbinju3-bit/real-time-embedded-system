//  Created by Mohammadreza Mousavi [mohmou] on 9/5/14.
//  Updated by Masoumeh Taromirad on 11/08/16.
//  Updated by Wagner Morais and Johannes van Esch on 28/08/18.
//  Copyright (c) 2014 by Mohammadreza Mousavi [mohmou]. All rights reserved.

#ifndef lab0_iregister_h
#define lab0_iregister_h

/**
 *  iRegister
 *  An iRegister is a structure which represents an 32-bit register and
 *  is equipped with standard operations to modify and display them.
 */ 
typedef struct{
    int content;
} iRegister;

/** @brief Resets all the bits of given register (set to 0)
 *
 *  @param r A pointer to a memory location of a iRegister data structure.
 * 
 *  @return void
 *  Pre-condition: iRegister != Null
 * 
 *  Post-condition: after resetAll(&r) all bits of iRegister are 0
 *                 i.e., r->content == 0
    *Properties: 
    -after resetAll(r), reg2str(*r)="00000000000000000000000000000000"
    -if setBit(i,r) is called after resetAll(r),only the i'th bit will change.

 * Test-cases:
 * 1.Allocate memory to an iRegister r.
       call resetAll(&r).
 *  confirm that printf("%s",reg2str(r)) prints all zeros.
 *2.After resetAll(&r),call setBit(0,&r),setBit(15,&r) and setBit(23,&r).
      *Display the result after each and every call by using:
 *    printf("%s",reg2str(r);
 */ 
void resetAll(iRegister *);
/** @brief Sets the i'th bit of the iRegister (to 1)
 * 
 * @param i is i'th bit of the iRegister to be set(0<=i<32).
 * 
 * @param r A pointer to a memory location of a iRegister data structure.
 * 
 * @return void
 * 
 * Pre-condition: 0 <= i < 32 and iRegister != Null
 *    All other bits remain unchanged.
 * 
 * post-condition: after setBit(i, &r) the i'th bit of iRegister is 1, 
 *     All other bits remain unchanged.
 * 
 * properties:
 * -After setBit(i,r), getBit(i,r)=1
 * -if getBit(j,r)=a before setBit(j,r) and j!=i,
 * -getBit(j,r)=a afer setBit(j,r)
 * 
 * Test-cases:
 *1.Allocate memory to an iRegister r.
 *  Call resetAll(&r).
 *   Call setBit(0, &r).
 *    printf("%s", reg2str(r)) shows the least significant bit set.
 * Example:
 *1.Call setBit(15, &r).
 *     printf("%s", reg2str(r)) shows the 16th bit set as well.
 *2.Call setBit(23, &r).
 *    printf("%s", reg2str(r)) shows the 24th bit set in addition.
 *After each call, display the result using:
 *       printf("%s", reg2str(r));
 */
void setBit(int, iRegister *);
/** @brief Sets all the bits of the iRegister (to 1)
 * 
 * @param r A pointer to a memory location of a iRegister data structure.
 * 
 * @param is ignored as we are setting all bits.
 * 
 * @return void
 * 
 * Pre-condition: iRegister != Null
 * post-condition: after setAll(&r) all bits of iRegister are 1
 *                 i.e., r->content == 0xFFFFFFFF
 * Properties:
 *  -after setAll(r), reg2str(*r)="11111111111111111111111111111111"
 *  -if resetBit(i,r) is called after setAll(r),only the i'th bit will change and other bits remain unchanged.
 * 
 *  Test-cases:
 *1.Allocate memory to an iRegister r.
 *  Call setAll(&r).
 *   printf("%s",reg2str(r)) prints all ones.
 *2.After setAll(&r),
 * This will confirm bit is set [call resetBit(0,&r),resetBit(15,&r) and resetBit(23,&r)].
 *  Display the result after each and every call by using:
 *    printf("%s",reg2str(r);
 */
void setAll(iRegister *);

/** @brief Returns the value of i'th bit of the iRegister. 
 * 
 *  @param i is i'th bit of the iRegister to be returned (0<=i<32).
 * 
 *  @param r A pointer to a memory location of a iRegister data structure.
 * 
 *  @return int The value of the i'th bit of the iRegister (0 or 1).
 * 
 * Pre-condition: 0 <= i < 32 and iRegister != Null
 * 
 * post-condition: getBit(i, &r) returns the value of the i'th bit of iRegister without changing any bit.
 * 
 * Properties:
 * -if setBit(i,r) is called then, getBit(i,r)=1
 * -if resetBit(i,r) is called then, getBit(i,r)=0
 * Also for j!=i, getBit(j,r) will be unaffected by getbit(i,r).
 * 
 * Test-cases:
 * 1.Allocate memory to an iRegister r.
 *    Call resetAll(&r).
 * verify that getBit(i,&r) returns 0 for all 0<=i<32.
 * 2.Call setBit(7, &r).
 *    Verify that getBit(7, &r) = 1, while getBit(j, &r) = 0 for j != 7.
 * 3.Call resetBit(7, &r).
 *    Verify that getBit(7, &r) = 0 again.
 */ 
int getBit(int, iRegister *);

/** @brief set 4 bit nibble from the given iRegister.
 * 
 * @param pos is the nibble position to be set (0<=pos<=7).
 * 
 * @param value Is the value to be set in the nibble (0<=value<=15).
 * 
 * @param r A pointer to a memory location of a iRegister data structure.
 * 
 * @return void
 * 
 * Pre-condition: 0 <= pos <= 7, 0 <= value <= 15 and iRegister != Null
 * 
 * post-condition: after assignNibble(pos, value, &r) the 4 bits of iRegister
 *                corresponding to the nibble position pos are set to value,
 *               all other bits remain unchanged.
 * properties:
 * after assignNibble(pos, value, &r), getNibble(pos, &r) = value
 * 
 * Test-cases:
 *  1. Allocate memory to an iRegister r.
 *     Call resetAll(&r).
 *     Call assignNibble(1, 0xF, &r).
 *     Verify that the least significant nibble is 1111, others are 0.
 *  Example :Call assignNibble(2, 0xA, &r).
 *     Verify that the second nibble is 1010, first nibble remains 1111,
 *     and higher bits remain 0.
 *  3. Display the result using:
 *        printf("%s", reg2str(r));
 */
void assignNibble(int, int, iRegister *);

/** @brief Returns the 4 bit nibble from the given iRegister.
 * 
 *  @param pos is the nibble position to be returned (0<=pos<=7).
 * 
 *  @param r A pointer to a memory location of a iRegister data structure.
 * 
 *  @return int The value of the nibble at the specified position.
 * 
 * Pre-condition: 0 <= pos <= 7 and iRegister != Null
 * 
 * post-condition: getNibble(pos, &r) returns the value of the nibble at position pos
 *                 without changing any bit.
 * 
 * Properties:
 * getNibble (pos,&r) dos not change any bit of iRegister.
 * getNibble(1, r) reads the least significant 4 bits.
 * getNibble(2, r) reads the second 4 bits.
 * 
 * Test-cases:
 * 1. Allocate memory to an iRegister r.
 *   Call resetAll(&r).
 *   Call assignNibble(1, 0xF, &r), assignNibble(2, 0xA, &r).
 *   Verify that getNibble(1, &r) returns 0xF.
 *   Verify that getNibble(2, &r) returns 0xA.
 *  2. Display the result using:
 *     printf("Nibble 1: %X, Nibble 2: %X\n", getNibble(1, &r), getNibble(2, &r));
 */
int getNibble(int, iRegister *);


/** @brief Returns a string of the given iRegister.
 * 
 * @param r is the iRegister to be converted to string.
 * 
 * @return char* A pointer to an array of 33 characters, with each character;
 *        where each character represents the corresponding bit of the iRegister:
 *                - '1' (ASCII 49) if the bit is set
 *                - '0' (ASCII 48) if the bit is cleared
 *  pre-condition: iRegister is a valid iRegister structure.
 * 
 * post-condition: the return string contains 32 characters representing the bits of the iRegister,
 * 
 * properties:
 *  Calling reg2str(r) does not modify the iRegister.
 *  - The string can be used for display or debugging purposes.
 *  - Each call returns a pointer to the bit-string; if dynamically allocated,
 *    the memory should be freed after use.
 *
 *  test-cases:
 *  1. Allocate memory to an iRegister r.
 *     Call resetAll(&r).
 *     Verify that reg2str(r) returns "00000000000000000000000000000000".
 *  2. Call setBit(0, &r)
 *    Example: setBit(15, &r), setBit(31, &r).
 *     Verify that reg2str(r) returns a string with '1' at positions 0, 15, 31 and '0' elsewhere.
 *  3. Display the result using:
 *        printf("%s\n", reg2str(r));
 */
char *reg2str(iRegister);

/** @brief shifts all the bits of the iRegister to the right by n palces (appends 0 from the left).
 *  
 * @param n Is the number of bits to shift (0<=n<=31).
 * 
 * @param r A pointer to a memory location of a iRegister data structure.
 * 
 * @return void
 * 
 * Pre-condition: 0 <= n <= 31 and iRegister != Null
 * 
 * post-condition: after shiftRight(n, r) the bits of iRegister are shifted to the right by n places,
 * (appends 0 from the left)
 * 
 * properties:
 * After shiftRight(n, r), for every i >= n, getBit(i, r) = getBit(i-n, r) before the shift.
 * Bits 0 through n-1 are cleared (set to 0).
 * Shifting by 0 has no effect.
 * 
 * Test-cases:
 * 1.Allocate memory to an iRegister r.
 *   Call resetAll(&r); then setBit(31, &r); // set MSB
 *   Call shiftRight(1, &r); 
 *   Verify that MSB is now 0 and the next bit is 1.
 * 2.Set multiple bits (e.g., 0, 15, 31) and call shiftRight(4, &r);
 *     Verify that all bits are shifted correctly and leftmost 4 bits are 0.
 * 3.Display the result using:
 *        printf("%s\n", reg2str(r))
 */
void shiftRight(int, iRegister *);

/** @brief Shifts all bits of the given iRegister to the left by n palces (appends 0 from the right).
 *
 *  @param n The number of positions to shift (0 <= n < 32)
 *
 *  @param r A pointer to a memory location of an iRegister data structure.
 *
 *  @return void
 *
 *  Pre-condition: r != NULL, 0 <= n < 32
 *
 *  Post-condition: after shiftLeft(n, r), each bit of iRegister is moved n positions
 *                  to the left (appends 0 from the right).
 *
 *  properties:
 *  - After shiftLeft(n, r), for every i <= 31 - n, getBit(i, r) = getBit(i+n, r) before the shift.
 *  - Bits 32-n through 31 are cleared (set to 0).
 *  - Shifting by 0 has no effect.
 *
 *  test-cases:
 *  1. Allocate memory to an iRegister r.
 *     Call resetAll(&r); then setBit(0, &r); // set LSB
 *     Call shiftLeft(1, &r); 
 *     Verify that LSB is now 0 and the next bit is 1.
 *  2. Set multiple bits (e.g., 0, 15, 31) and call shiftLeft(4, &r);
 *     Verify that all bits are shifted correctly and rightmost 4 bits are 0.
 *  3. Display the result using:
 *        printf("%s\n", reg2str(r));
 */

void shiftLeft(int, iRegister *);

/** @brief Resets the i'th bit of the iRegister (to 0)
 *
 *  @param i Is i'th bit of the iRegister to be reset
 * 
 *  @param r A pointer to a memory location of a iRegister data structure.
 * 
 *  @return void
 * 
 *  Pre-condition: 0 <= i < 32 and iRegister != Null
 * 
 *  Post-condition: after reset(i, r) the i'th bit of iRegister is 0, all other 
 *  bits remain unchanged
 *  properties: 
 *  after resetBit(i, r),  getBit(i, r) = 0
 *  if getBit(i, r) == 0 then  
 *    getBit(j, r) returns the same value for all 
 *  0 <= j < 32 and j <> i before and after resetBit(i, r)
 * 
 *  test-cases: 
 *  1,2,3. Allocate memory to an iRegister r
 *  first do resetAll(&r),
 *  then set the i'th bit of &x by setBit(i, &r) for i = 0, 15 and 23 and then
 *  display the result after each and every call by 
 *    printf("%s",reg2str(r)) 
 */
void resetBit(int, iRegister *);

#endif
