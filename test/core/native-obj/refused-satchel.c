/* Our own writing (alp-cures-0102): a structure in a register beside a place in memory it may lie in itself.
 * nobj-refused: which the operand
 */
struct entry { unsigned long bits; };
unsigned long odd(struct entry e) { __asm__("addq %1, %0" : "+r"(e) : "m"(e) : "cc"); return e.bits; }
