/* Our own writing: a sluice keeper's sums. Each condition is made of numbers the compiler knows, and a part of it, the keeper's own count, has it worked out at once: a sum of several
 * parts goes step by step, each in the type of its own two, two literals are compared by their bytes, and a comparison with a 128-bit number is made in 128 bits.
 * nobj-mutant: sum-type
 * nobj-mutant: compare-units
 * nobj-mutant: compare-wide
 */
typedef unsigned __int128 deep; typedef __int128 level;
#define LAID static inline __attribute__((__always_inline__))
static int keeper(int x) { return 1; }

/* two unsigned ones wrap before a long joins them; at the side, where a long is first, none does */
static int brim(int x) { unsigned a = -1, b = 1; long c = x; return a + b + c == 1; }
static int brim_first(int x) { unsigned a = -1, b = 1; long c = x; return c + a + b == 1; }
int brims(int n) { if (brim(1)) n += 7; else n += 9; if (brim_first(1)) n += 70; else n += 90; return n; }
int drop(int n) { unsigned a = 1, b = 2; long c = 0; if (keeper(1) && a - b - c > 0) n += 7; else n += 9; if (keeper(1) && c + a - b < 0) n += 70; else n += 90; return n; }
int gates(int n) { unsigned a = 65536, b = 65536; long c = 1; if (keeper(1) && a * b * c != 0) n += 7; else n += 9; if (keeper(1) && c * a * b != 0) n += 70; else n += 90; return n; }
int marks(int n) { int a = -1; unsigned b = 0; long c = 0; if (keeper(1) && (a | b | c) > 0) n += 7; else n += 9; if (keeper(1) && (a ^ b ^ c) > 0) n += 70; else n += 90; if (keeper(1) && (c | a | b) < 0) n += 700; else n += 900; return n; }
int four(int n) { unsigned a = -1; if (keeper(1) && a + 1u + 1ul + 4294967295u == 4294967296ul) n += 7; else n += 9; return n; }
LAID int laid(unsigned a, unsigned b, unsigned long c) { if (__builtin_constant_p(a - b - c) && a - b - c > 4294967295ul) return 7; return 9; }
int lays(int n) { return n + laid(0, 1, 0); }
/* U+FF5E is before U+1F600 by its bytes, and behind it by halves of 16 bits */
int order(int n) { if (__builtin_strcmp("\357\275\236", "\360\237\230\200") < 0) n += 7; else n += 9; if (__builtin_strcmp("\360\237\230\200", "\357\275\236") > 0) n += 70; else n += 90; if (__builtin_strcmp("gate", "gates") < 0) n += 700; else n += 900; return n; }
/* an int below nought is a large one beside an unsigned 128-bit number, and below it beside a signed one */
int depth(int n) { int a = -1; if (keeper(1) && (deep)5 > a) n += 7; else n += 9; if (keeper(1) && (level)5 > a) n += 70; else n += 90; return n; }
