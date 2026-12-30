#ifndef SHARED_H
#define SHARED_H
#include "sub/deep.h"
/* a name at a line's end, its parenthesis on the next:
 * and a comment \
   with a splice */
#define TWICE(x) ((x) + (x))
#define SELF SELF + 1
#define LATER(x) NOW(x)
#define PASTE3(a, b, c) a ## b ## c
#ifdef UNIT_B
#define NOW(x) [x]
#else
#define NOW(x) <x>
#endif
static inline int shared(int a, int b)
{
	int r = TWICE
	(a) + SELF; // a line comment \
	   that goes on
	r += LATER(b) 0x1e+2 1.5e-3 .5f a\
b L'\'' "q\"x" u8"s";
	return PASTE3(r, , a)->x ... <<= >>= %: <: :>;
}
#endif
#pragma GCC diagnostic push
extern int again; /* read at every entry */
