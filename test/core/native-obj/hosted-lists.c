/* Our own writing: functions a program's start and end call by their addresses in lists, in the order of their numbers.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: ctor-none
 * nobj-mutant: ctor-unnumbered
 * nobj-mutant-arm64: ctor-none
 * nobj-mutant-arm64: ctor-unnumbered
 */
extern int puts(const char *);
int order = 1;
static void __attribute__((constructor)) plain(void) { order = order * 10 + 4; puts("plain"); }
static __attribute__((constructor(1000))) void thousand(void) { order = order * 10 + 3; puts("thousand"); }
void __attribute__((__constructor__(300))) three(void) { order = order * 10 + 2; puts("three hundred"); }
static void __attribute__((destructor(200))) last(void) { puts("last"); }
static void __attribute__((destructor)) first(void) { puts("first"); }
static void __attribute__((constructor(500), destructor(500))) both(void) { order = order * 10 + 5; puts("both"); }
static void never(void) { puts("never"); }
int asked(void) { return order; }
/* (what --regs makes other code of: the functions above are the same without) */
long weighed(const int *p, int n) { long s = 0, t = 1, u = 3; for (int i = 0; i < n; i++) { s += p[i] * t; t += s ^ i; u = u * 5 + (s & t); if (u & 8) t -= u >> 3; } return s * u + t; }
