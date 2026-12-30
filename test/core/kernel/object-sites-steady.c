/* A number that stands in an object no program may write (doc/core/SPEC.md §15.55): gcc takes `lids` and `open` for 3 and 1 wherever they are read (15.2, -O1 and -O2), so what
   only another number would run is gone, with the call that ends the build in it, and an assertion asked of one is decided. One that is volatile (`gauge`), or that the unit
   may write (`level`), is read when the program runs; a parameter of the same name is another. Before, c2r left the calls to rustc's optimizer and refused `lid`.
   Judged with object-sites-steady.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-no-text: past() */
/* c2r-text: extern_read(1) */
/* c2r-mutant: sites-steady */
void past(void) __attribute__((__error__("past the end")));
int extern_read(int);
static const int lids = 3;
static const _Bool open = 1;
static const unsigned char round = 260;
static const volatile int gauge = 5;
static int level = 2;
const int shut = 2;
int boxes(int k) { if (lids > 3 && k) past(); return k * lids; }
int doors(int k) { int n = 0; while (k-- > 0) n += open ? k : (past(), 0); return n; }
int wheels(int k) { switch (round) { case 4: k += 4; break; default: past(); } return k; }
static inline __attribute__((__always_inline__)) int lid(int n) { if (__builtin_constant_p(n) && n != 3) past(); return n + 1; }
int covers(int k) { return lid(lids) * k; }
int gauged(int k) { if (gauge != 5) extern_read(1); return k + gauge; }
int levels(int k) { if (level != 2) extern_read(level); level = k; return level; }
int own(int lids) { if (lids != 3) extern_read(lids); return lids; }
int gates(int k) { if (shut != 2) past(); return k + shut; }
int inner(int k) { extern const int shut; if (shut > 2) past(); return k - lid(shut + 1); }
