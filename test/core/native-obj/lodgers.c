/* --place-small: a small static function stands in its callers although C doesn't say always_inline; what gcc or a kernel's checks would see another way there keeps its own body.
   Our own writing: lodgers (goes_) and those who keep their own house (kept_). The other side's functions all stand apart, so that both say the same of where a call comes from.
   nobj-with: --regs body --peep all --place-small=40
   nobj-opts: -fno-inline -mno-sse
   nobj-ours: -finline
   nobj-opts-arm64: -fno-inline -ftrivial-auto-var-init=zero
   nobj-absent: goes_[a-z]*$
   nobj-symbol: kept_attr
   nobj-symbol: kept_cold
   nobj-symbol: kept_used
   nobj-symbol: kept_quiet
   nobj-symbol: kept_loud
   nobj-symbol: kept_bare
   nobj-symbol: kept_start
   nobj-symbol: kept_from
   nobj-symbol: kept_stack
   nobj-symbol: kept_spot
   nobj-symbol: kept_big
   nobj-symbol: kept_here
   nobj-symbol: kept_room
   nobj-symbol: kept_many
   nobj-section: .init.text AX
   nobj-mutant: small-off
   nobj-mutant: small-attrs
   nobj-mutant: small-agree
   nobj-mutant: small-section
   nobj-mutant: small-named
   nobj-mutant: small-frame
   nobj-mutant: small-stack
   nobj-mutant-arm64: small-frame:nowhere
   nobj-mutant: small-asm-label
   nobj-mutant: small-turns
   nobj-mutant: small-size
   nobj-mutant: once-label
   nobj-mutant: once-stack
   nobj-mutant: place-statics
   nobj-mutant: peep-asm-reads
   nobj-mutant: once-frame */
#define QUIET __attribute__((no_instrument_function))
extern int mark(int); extern int fill(char *, int); extern int note(int);
extern int coins;
/* these go in: a value, a store, a way back in the middle, a loop, a memory and a static of its own, one in another, a call that keeps its order */
static int goes_sum(int a, int b) { return a * 3 + b; }
static inline void goes_put(int *p, int v) { *p = v; coins += v; }
static int goes_most(int a, int b) { if (a > b) return a; return b; }
static int goes_round(int n) { int s = 0; while (n > 0) { s += n; n -= 3; } return s; }
static int goes_memo(int n) { static int runs = 5; int a[2]; a[0] = n; a[1] = ++runs; return a[n & 1] + runs; }
static long goes_both(int a, long b) { return goes_sum(a, 1) * b; }
static int goes_note(int a) { return note(a + 1) - a; }
static QUIET inline int goes_quiet(int a) { return a ^ 9; }
/* an asm statement that names nothing it takes (x86), behind a test; what the caller holds is asked behind it */
#ifdef __x86_64__
static inline void goes_fill(char *p, long n, int v) { asm volatile("rep stosb" : "+D"(p), "+c"(n) : "a"(v) : "memory"); }
#else
static inline void goes_fill(char *p, long n, int v) { asm volatile("1: cbz %1, 2f\n\tstrb %w2, [%0], #1\n\tsub %1, %1, #1\n\tb 1b\n2:" : "+r"(p), "+r"(n) : "r"(v) : "memory"); }
#endif
static unsigned char goes_low(int v) { return v; }
/* and these don't: their attributes, a caller that is traced or guarded another way, a section border */
static __attribute__((__noinline__)) int kept_attr(int a) { return a ^ 21; }
static __attribute__((__cold__)) int kept_cold(int a) { return a - 21; }
static __attribute__((used)) int kept_used(int a) { return a * 3 - mark(2); }
static QUIET int kept_quiet(int a) { return a + 77; }
static int kept_loud(int a) { return a + 78; }
static __attribute__((no_stack_protector)) int kept_bare(int a) { return a + 79; }
static int kept_start(int a) { return a + 80; }
/* a table names it; it calls itself: both would be seen elsewhere */
static int kept_named(int a) { return mark(0) + a; }
static int kept_turn(int n) { return n ? kept_turn(n - 1) + mark(1) : 1; }
/* the way back, the stack's place, a name an asm statement makes, a label's address, room on the stack, arguments without end */
static const void *kept_from(void) { return __builtin_return_address(0); }
#ifdef __x86_64__
register unsigned long place asm("rsp");
#else
register unsigned long place asm("sp");
#endif
static unsigned long kept_stack(void) { return place; }
static int kept_spot(int a) { asm volatile("kept_nail:\n\tnop" : : : "memory"); return a + 1; }
static const void *kept_here(void) { here: return &&here; }
static int kept_room(int n) { char *p = __builtin_alloca(n + 1); return fill(p, n + 1); }
static int kept_many(int n, ...) { __builtin_va_list l; int r; __builtin_va_start(l, n); r = __builtin_va_arg(l, int) + n; __builtin_va_end(l); return r; }
static int kept_big(int a, int b) { int s = a; s = s * 3 + b; s ^= a >> 2; s = s * 5 + b; s ^= a >> 3; s = s * 7 + b; s ^= b >> 4; s = s * 9 - a; s ^= b >> 5; return s; }

int (*const table[])(int) __attribute__((section(".table"))) = { kept_named };
int (*const others[])(int) = { kept_named, kept_turn, kept_used };
int sums(int a) { int r = goes_sum(a, 2) + goes_sum(2, a) * 5; int m = goes_most(r, a), c = goes_most(coins, 7); goes_put(&r, m); goes_put(&coins, c); return r + goes_low(a) + goes_low(a * 77); }
int loops(int n) { int i, s = 0; for (i = 0; i < n; i++) { s += goes_round(i); if (goes_round(s) == 5) continue; s ^= goes_memo(i); } return s; }
long memos(int n) { int a[3]; long r; a[0] = n + 100; a[1] = goes_memo(n); a[2] = goes_memo(n + 1); fill((char *) (a + 2), 3); r = goes_both(a[1], 1L << 33) + goes_both(n, a[2]); return r * 3 + a[0]; }
long fills(int n, char *p) { long k = n * 5L, m = n ^ 6; if (!(m == 5)) goes_fill(p, m, n + 1); if (k > 9) goes_fill(p + 2, 3, n); return k * 7 + m + p[1] * 3 + p[3]; }
int notes(int n) { return goes_note(n) * 10 + goes_note(n + 1) + goes_quiet(n) + goes_quiet(n + 3); }
int attrs(int n) { return kept_attr(n) + kept_attr(n + 1) * 3 + kept_used(n) + kept_used(n - 1) + kept_cold(n) + kept_cold(n + 1); }
int traced(int n) { return kept_quiet(n) + kept_quiet(n + 1) * 3; }
QUIET int untraced(int n) { return kept_loud(n) + kept_loud(n + 1) * 3; }
int guarded(int n) { return kept_bare(n) + kept_bare(n + 1) * 3; }
__attribute__((section(".init.text"))) int starts(int n) { return kept_start(n) + kept_start(n + 1) * 3; }
int named(int n) { return kept_named(n) + kept_named(n + 1) * 3; }
int turns(int n) { return kept_turn(n) + kept_turn(1); }
int back(void) { const char *p = kept_from(), *q = kept_from(); return (unsigned long) (p - (const char *) back) < 100 && (unsigned long) (q - (const char *) back) < 100; }
int stands(void) { unsigned long p = kept_stack(); return p <= (unsigned long) __builtin_frame_address(0) && p == kept_stack(); }
int spots(int n) { return kept_spot(n) * 3; }
int heres(void) { return kept_here() == kept_here(); }
int rooms(int n) { int i, s = 0; for (i = 0; i < n; i++) s = s * 3 + kept_room(i & 15); return s; }
int manys(int n) { return kept_many(n, 5) + kept_many(2, n); }
int bigs(int n) { return kept_big(n, 3) + kept_big(5, n); }
