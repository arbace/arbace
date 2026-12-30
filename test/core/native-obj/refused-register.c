/* Our own writing. nobj-refused: register variable */
register unsigned long kept __asm__("r15");
unsigned long get(void) { return kept; }
