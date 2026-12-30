/* A call's arguments on aarch64: gcc evaluates them left to right, on x86-64 right to left; the callee first on both, and a structure by value read at the
   call, after them all (doc/core/SPEC.md §15.69). Judged: this C and its harness by the pinned gcc 15.2.0 on an arm64 host (a64-args.out, its
   output, at -O0 and -O2). The Rust is judged as a text alone, by the lines below. Arbace's own, EPL-1.0. */
/* c2r-machine: :args */
/* c2r-mutant: args-turn */
/* c2r-mutant: struct-turn */
/* c2r-text: three(s(1), s(2), s(3)) */
/* c2r-text: let c2r_v1 = s(1) as i64; */
extern void note (int k); extern void got (long a, long b, long c);
struct pair { long a, b; }; struct big { long a[6]; }; typedef int (*fn) (int, int, int);
int c; struct pair sp; struct big sb;
#define N __attribute__ ((noinline))
N int s (int k) { note (k); return k; }
N int set (int *p, int k) { note ('s'); *p = k; return k; }
N int setp (struct pair *p, int k) { note ('p'); p->a = k; return k; }
N int setb (struct big *p, int k) { note ('b'); p->a[0] = k; return k; }
N int three (int x, int y, int z) { got (x, y, z); return x; }
N int other (int x, int y, int z) { got (100 + x, y, z); return x; }
extern int vari (const char *f, ...);
N int hasp (struct pair p, int x, struct pair q) { got (p.a, x, q.a); return 0; }
N int hasb (int x, struct big p, int y) { got (x, p.a[0], y); return 0; }
static inline __attribute__ ((always_inline)) int inl (int x, int y, int z) { got (x, y, z); return x; }
static int plain (int x, int y, int z) { got (x, y, z); return x; }
N fn pick (int k) { s (k); return three; } struct ops { fn f; } ops = { three };
N int swap (int k) { note ('w'); ops.f = other; return k; }
#define R(x) ({ int t_ = (x); t_; })
extern int count (const char *f, ...);
#define IN c = 1; sp.a = 1; sb.a[0] = 1; ops.f = three; int lo = 1; (void) lo;
void row0 (void) { IN three (s (1), s (2), s (3)); }
void row1 (void) { IN vari ("", s (1), s (2), s (3)); }
void row2 (void) { IN inl (s (1), s (2), s (3)); }
void row3 (void) { IN plain (s (1), s (2), s (3)); }
void row4 (void) { IN three (R (s (1)), R (s (2)), R (s (3))); }
void row5 (void) { IN inl (R (s (1)), R (s (2)), R (s (3))); }
void row6 (void) { IN pick (0) (s (1), s (2), s (3)); }
void row7 (void) { IN ops.f (swap (1), s (2), s (3)); }
void row8 (void) { IN three (c, set (&c, 5), c); }
void row9 (void) { IN three (lo, set (&lo, 5), lo); }
void row10 (void) { IN three ((s (1), c), set (&c, 7), s (3)); }
void row11 (void) { IN hasp (sp, setp (&sp, 9), sp); }
void row12 (void) { IN hasb (setb (&sb, 9), sb, setb (&sb, 8)); }
void row13 (void) { IN hasb (sb.a[0], sb, setb (&sb, 8)); }
void row14 (void) { IN three (s (three (s (1), s (2), 0)), s (4), s (5)); }
void row15 (void) { IN three (s (1) + s (2), s (3), s (4)); }
void row16 (void) { IN count ("", s (1), (long) s (2), sp.a, setp (&sp, 9), sp.a); }
/* a copy written in place: its target first */
N long *at (int k) { note (k); return &sb.a[k]; }
void row17 (void) { IN __builtin_memcpy (at (1), at (2), 8); }
void row18 (void) { IN __builtin_memset (at (3), s (4), 8); }
/* the value looked at before what is expected of it */
void row19 (void) { IN got (__builtin_expect (s (1), s (2)), __builtin_expect (c, set (&c, 5)), c); }
void row20 (void) { IN if (__builtin_expect (s (0), s (3))) note (4); else note (5); }
