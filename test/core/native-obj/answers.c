/* Our own writing (knative-1226): __builtin_constant_p of a parameter is the call's to answer in a function that is laid into its caller. A printer of fields: a width the
 * text gives fits the paper, one that only the run knows is measured against it first, however many functions hand it on. How often it measured is what the program shows.
 * nobj-mutant: call-answer
 */
#define LAID static inline __attribute__((always_inline))
extern int measured(int width);
extern void counted(long, int);

LAID int field(char *to, const char *word, int width) { int w = width, i; if (!__builtin_constant_p(width)) w = measured(width); for (i = 0; i < w; i++) to[i] = *word ? *word++ : '.'; to[i] = 0; return i; }
LAID int row(char *to, const char *a, const char *b, int width) { int n = field(to, a, width); return n + field(to + n, b, width); }
LAID int framed(char *to, const char *a, const char *b, int width) { int half = width / 2, n = field(to, "|", 1); n += row(to + n, a, b, half); return n + field(to + n, "|", 1); }
int fixed(char *to, const char *a) { return field(to, a, 8); }
int running(char *to, const char *a, int width) { return field(to, a, width); }
int three(char *to, const char *a, int width) { int n = field(to, a, 6); n += field(to + n, a, width); return n + field(to + n, a, 9); }
int rows(char *to, const char *a, const char *b, int width) { int n = framed(to, a, b, 12); return n + framed(to + n, a, b, width); }
int by_local(char *to, const char *a) { int width = sizeof(long); return field(to, a, width); }

/* the answer as a value, negated, in a sum, chosen by, in a chain and in a switch */
LAID int kind(long n) { int known = __builtin_constant_p(n); return known * 10 + !__builtin_constant_p(n); }
LAID int choice(long n) { return __builtin_constant_p(n) ? 3 : 4; }
LAID int chain(long n, int run) { if (__builtin_constant_p(n) && run > 2) return 1; if (!__builtin_constant_p(n) || run == 1) return 2; return 3; }
LAID int sorted(long n) { switch (__builtin_constant_p(n)) { case 0: counted(n, 0); return 5; default: return 6; } }
LAID int more(long n) { if (__builtin_constant_p(n * 3 + 1) && n * 3 + 1 < 20) return 7; else if (__builtin_constant_p(n)) return 8; return 9; }
int kinds(long n) { return kind(5) * 100 + kind(n); }
int choices(long n) { return choice(0) * 10 + choice(n); }
int chains(long n, int run) { return chain(7, run) * 10 + chain(n, run); }
int sorts(long n) { return sorted(1) * 10 + sorted(n); }
int mores(long n) { return more(2) * 100 + more(200) * 10 + more(n); }

/* asked before the parameter is written; and two parameters, one of them known */
LAID long down(long n) { long s = 0; if (!__builtin_constant_p(n)) counted(n, 2); while (n > 0) { s += n; n -= 3; } return s; }
long downs(long n) { return down(10) * 1000 + down(n); }
LAID long two(long a, long b) { long r = a - b; if (__builtin_constant_p(a)) r += 100; if (__builtin_constant_p(b)) r += 10000; return r; }
long twos(long a, long b) { return two(1, b) + two(a, 2) * 3 + two(3, 4) * 5 + two(a, b) * 7; }

/* an arm that is there for a constant alone, whose statement takes it as an immediate */
#ifdef __aarch64__
#define ADDED(r, k) __asm__("add %0, %0, %1" : "+r" (r) : "I" (k))
#else
#define ADDED(r, k) __asm__("add %1, %0" : "+r" (r) : "i" (k) : "cc")
#endif
LAID long plus(long r, long k) { if (__builtin_constant_p(k)) ADDED(r, k); else { counted(k, 3); r += k; } return r; }
long pluses(long r, long k) { return plus(r, 12) * 3 + plus(r, k) + plus(r, 40); }
