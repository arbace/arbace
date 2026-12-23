// #if's arithmetic is intmax_t's and uintmax_t's (C 6.10.2/7, 6.5.8, 6.5.14 to 6.5.16; fault-classes-1223): a shift has its left operand's
// type, && and || give 1 or 0 of type int, a conditional has its operands' common type though one is not evaluated
#include <cstdio>
#if (-8 >> 1u) < 0
#define A 1
#else
#define A 0
#endif
#if (2 && 3) == 1
#define B 1
#else
#define B 0
#endif
#if (0u || 0) - 1 < 0
#define C 1
#else
#define C 0
#endif
#if (1 ? -1 : (1 + 0u)) > 0
#define D 1
#else
#define D 0
#endif
#if 0 && (1 ? 1 / 0 : 2)
#define E 0
#else
#define E 1
#endif
#if -(9223372036854775808u) == 9223372036854775808u && -1 > 0u
#define F 1
#else
#define F 0
#endif
#if (1 ? -1 : !1u) < 0 && (1 ? -1 : !0u) < 0
#define G 1
#else
#define G 0
#endif
int main() { printf("%d %d %d %d %d %d %d\n", A, B, C, D, E, F, G); }
