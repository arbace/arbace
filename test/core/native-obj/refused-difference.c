/* Our own writing (krev-1226). nobj-refused: (- p (conv (* int) 8)) */
/* two elements: the second address was taken for a number of elements, which gave -16 */
static inline __attribute__((__always_inline__)) long apart(int *const p) { long r; __asm__("movq %1, %0" : "=r"(r) : "i"((long)(p - (int *)8))); return r; }
long two(void) { return apart((int *)16); }
