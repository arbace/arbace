/* Two functions that are refused before they have any code, beside one that is made: with the options that lay functions into others, and make one that fails again alone, the unit's row still names
   each and why (it ended with a null pointer at the first). Our own writing.
   nobj-with: --regs body --place-always --known-calls
   nobj-refused: level: __builtin_return_address (1) */
static inline __attribute__((__always_inline__)) int in_twice(int x) { return 2 * x; }
int around(int x) { int inner(int y) { return y + x; } return inner(in_twice(x)); }
int made(int x) { return in_twice(x) + 1; }
void *level(void) { return __builtin_return_address(1); }
