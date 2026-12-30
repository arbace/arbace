/* The return address (doc/core/SPEC.md §15.36) of a function whose arguments take all six registers: the wrapper calls the body, so the
   stack is to be aligned at that call, the results kept in their registers and the narrow arguments' words whole. `level` is the harness's:
   the low bits of its stack pointer at its first instruction, 8 when its caller's stack is aligned. Aligned to 16, a hosted program's
   (c2r-stack): the kernel's stack of 8 is object-retaddr-stack8.c's.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-stack.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-stack: 16 */
/* c2r-mutant: ra-pad */
/* c2r-mutant: ra-reg */
struct three { char c[3]; };
struct two { long v; void *from; };
struct wide { long a[4]; void *from; };
extern void note(void *from);
extern int level(void);

/* none, one, two and three words on the stack: with and without the padding */
void *none(int a, int b, int c, int d, int e, int f) { int l = level(); return l == 8 && a == 1 && f == 6 ? __builtin_return_address(0) : 0; }
void *one(int a, int b, int c, int d, int e, int f, _Bool g) { int l = level(); return l == 8 && a == 1 && f == 6 && g ? __builtin_return_address(0) : 0; }
void *two(int a, int b, int c, int d, int e, int f, short g, struct three h) {
  int l = level(); return l == 8 && a == 1 && f == 6 && g == -7 && h.c[0] == 7 && h.c[2] == 9 ? __builtin_return_address(0) : 0;
}
void *three(int a, int b, int c, int d, int e, int f, unsigned char g, double x, long h, float y, unsigned i) {
  int l = level(); return l == 8 && a == 1 && f == 6 && g == 200 && h == 8 && i == 9 && x == 0.5 && y == 1.5f ? __builtin_return_address(0) : 0;
}
/* what the body returns: two registers, a floating one, memory, whose hidden pointer takes the first register */
struct two both(int a, int b, int c, int d, int e, int f, int g) { struct two t = { level() + a + f + g, __builtin_return_address(0) }; return t; }
__int128 long_(int a, int b, int c, int d, int e, int f, long g) { note(__builtin_return_address(0)); return ((__int128)g << 64) + level() + f; }
double real(int a, int b, int c, int d, int e, int f, int g) { note(__builtin_return_address(0)); return level() + f + g + 0.25; }
struct wide hidden(int a, int b, int c, int d, int e, int f) { struct wide w = { { level(), a, e, f }, __builtin_return_address(0) }; return w; }
