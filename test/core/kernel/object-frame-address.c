/* The address of a function's frame (doc/core/SPEC.md §15.36): the place of the caller's rbp, below the return address, in a naked wrapper
   that makes the frame as gcc's function does; an inline function's is the frame of the one it is inlined into. Arguments that leave a
   register, that take all six, words on the stack; both addresses in one function. The Rust is compiled as the
   kernel's units are, its stack kept at a multiple of 8 only: `level` answers as in gcc's object where the caller saved an odd number of
   registers. So first, six and eight keep one value across the call, their a, and what else they reckon goes into `got` before it, in two
   steps, for which the other registers suffice.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-frame-address.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: fa-place */
/* c2r-mutant: ra-own */
/* c2r-mutant: ra-pad */
/* the harness's: its stack pointer before the call, the place it called from, and the number that it prints beside the result */
extern unsigned long noted;
extern char *called;
extern volatile long got;
extern int level(void);

void *frame(void) { return __builtin_frame_address(0); }

/* one number of both: how many words the frame is below the harness's mark, and 100 more where the function would go back elsewhere */
static inline __attribute__((__always_inline__)) long below(void)
{
	long words = (long)(noted - (unsigned long)__builtin_frame_address(0)) / 8;
	return __builtin_return_address(0) == called ? words : words + 100;
}
/* the word that stands there */
static inline __attribute__((__always_inline__)) unsigned long word(void) { return *(unsigned long *)__builtin_frame_address(0); }
long first(int a) { got = below(); return a + level(); }
long caller(int a) { return word() + a; }
/* asked twice, beside an array of its own */
static inline __attribute__((__always_inline__)) long again(int k) { return k ? below() * k : -1; }
long twice(int k) { volatile long own[5]; own[k] = below(); return own[k] * 1000 + again(k) + level(); }

/* all six registers, and none, one and two words on the stack after them */
long six(int a, int b, int c, int d, int e, int f) { got = 2 * b + 3 * c + 4 * d + 5 * e + 6 * f; got += below() * 1000; return a + level(); }
long seven(int a, int b, int c, int d, int e, int f, short g) { return below() * 1000 + a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + level(); }
long eight(int a, int b, int c, int d, int e, int f, short g, long h) { got = c - b - d + e - f + g + 8 * h; got += below() * 1000 + word(); return a + level(); }
