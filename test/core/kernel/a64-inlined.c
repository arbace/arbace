/* What a call hands a function that is `inline` alone (doc/core/SPEC.md §15.56). a64-inlined.o is gcc 15.2's object of this very text: it holds neither `twofold` nor `further`, so gcc inlined every call of them, and the answer of `look`'s question is
   the call's own: c2r_ckI hands it down, 1 from `fixed` and `deeper`, 0 from `varied`. 0 stays the answer of `apart`, noinline, of `named`, whose address `table` holds, and of `outward`, no `inline`, whatever gcc makes of them, so the harness calls none of these with a constant (nor `inside`).
   Eggs, four to a nest: on the questions of `nested` and `halves` an assertion hangs, `past`'s, which the object doesn't hold: it held in every copy, so their answer is the call's own too, and that of `rows`, whose result `nested` stands behind in `laid` and which has its question after it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-inlined.o */
/* c2r-text: twofold(a, 4, true) */
/* c2r-text: further(a, 5, true) */
/* c2r-text: further(a, n, false) */
/* c2r-text: apart(6) */
/* c2r-text: named(7) */
/* c2r-text: outward(8) */
/* c2r-text: halved(a, 1, 8, true) */
/* c2r-text: bedded(a, 1, 8, true) */
/* c2r-text: rows(n, c2r_ck3) */
/* c2r-mutant: ck-param */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
void checked(int);
int ask(int);
ALWAYS int look(int n) { if (!KNOWN(n)) checked(n); return ask(n); }
static inline int twofold(int a, int n) { return look(n) + a; }
static inline int further(int a, int n) { return twofold(a + 1, n) * 2; }
int fixed(int a) { return twofold(a, 4); }
int deeper(int a) { return further(a, 5); }
int varied(int a, int n) { return further(a, n); }
static inline __attribute__((__noinline__)) int apart(int n) { return look(n) + 1; }
int beside(void) { return apart(6); }
static inline int named(int n) { return look(n) + 2; }
int (*const table[1])(int) = { named };
int direct(void) { return named(7); }
static int outward(int n) { return look(n) + 3; }
int plain(void) { return outward(8); }
/* n eggs, and no nest of fewer than four among them where the number is known */
ALWAYS int nested(int spare, int n) { int eggs = look(n) + spare; if (n % 4 && KNOWN(n)) past(); return eggs; }
ALWAYS int halves(int n) { int half = ask(n / 2); if (KNOWN(n)) { if (n % 4) past(); half += n; } else checked(n); return half; }
static inline int halved(int a, int b, int n) { return halves(n) + a + b; }
int inside(int a) { return halved(a, 1, 8); }
/* the nests in a row are counted first, the last one perhaps not full */
ALWAYS int rows(int n) { int nests = n / 4 + (n % 4 != 0); if (!KNOWN(n)) checked(n); return nests; }
static inline int laid(int a, int b, int c, int n) { int sum = rows(n) + a; if (sum > a) sum += nested(b, n); return sum * c; }
int both(int a) { return laid(a, 1, 2, 8); }
static inline int bedded(int a, int b, int n) { return nested(b, n) + a; }
int within(int a) { return bedded(a, 1, 8); }
int without(int a, int n) { return bedded(a, 2, n & 7); }
