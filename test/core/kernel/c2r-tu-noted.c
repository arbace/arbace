/* A pair whose unit the checker notes something of (c2r-noted-order.c). Its harness: c2r-tu-noted.main.c. Arbace's own, EPL-1.0.
   c2r-expect: tu/(unit) c2r-symbol the attribute hardbool, which c2r does not print
   c2r-refused: c2r-symbol */
typedef char __attribute__ ((__hardbool__ (0x5a, 0x3c))) hard;
hard on = 1;
int first (void) { return *(unsigned char *) &on; }
