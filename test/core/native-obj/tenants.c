/* --place-always: a function that C calls always_inline stands in each of its callers (in_), wherever the call is and whatever it gives back; the one that can't is named with its reason in the unit's row (out_).
   Our own writing.
   nobj-with: --regs body --place-always
   nobj-opts: -mno-sse
   nobj-opts-arm64: -ftrivial-auto-var-init=zero
   nobj-absent: in_[a-z]*$
   nobj-symbol: out_room
   nobj-row: always_inline but called: out_room (storage on the stack)$
   nobj-mutant: once-comma
   nobj-mutant: once-address
   nobj-mutant: once-further
   nobj-mutant-arm64: once-further:nowhere
   nobj-mutant: once-pair
   nobj-mutant: once-never
   nobj-mutant: always-apart
   nobj-mutant: always-static
   nobj-mutant: always-copy
   nobj-mutant: always-pair
   nobj-mutant: always-silent */
typedef unsigned long u64; typedef unsigned __int128 u128;
#define IN static inline __attribute__((__always_inline__))
struct two { u64 a, b; }; struct tri { u64 a, b, c; };
extern int note(int);
extern unsigned notes;
/* no value, and a loop and ways back in it: after a comma, in a loop's condition and step, in an arm, in a statement expression */
IN void in_marks(int *p) { int i; for (i = 0; i < 5; i++) { if (p[i] == 3) return; if (p[i] == 4) { p[i] = 0; continue; } switch (p[i]) { case 1: p[1]++; break; case 2: p[2]++; return; default: p[0]--; } } }
IN void in_open(void) { asm volatile("nop" ::: "memory"); notes = notes * 3 + 1; }
int commas(int *p) { int r = (in_open(), p[1]); r += ({ in_marks(p); in_open(); 1; }); return r > 4 ? (in_open(), notes) : (in_marks(p), in_open(), r); }
int loops(int *p) { int n = 0; for (in_marks(p); in_open(), p[0] > -9; in_marks(p)) n += p[0]--; while (in_marks(p), n++ < 5) in_open(); do in_open(); while (in_marks(p), p[0]-- > -20); return n + notes; }
/* two registers, memory, a wide integer */
IN struct two in_pair(u64 a) { struct two t; t.a = a * 3; if (a > 7) { t.b = a; return t; } t.b = note(a); return t; }
IN struct tri in_memory(u64 a) { struct tri t = {a, a ^ 5, notes}; return t; }
/* (in_memory asks notes, which in_pair may change: no call with both where that is open) */
IN u64 in_taken(struct two t, struct tri u) { t.a += u.c; return t.a - t.b + u.a * u.b; }
IN u64 in_high(u64 a, u64 b) { return ((u128) a * b) >> 60; }
IN u128 in_wide(u64 a, u128 b) { return b * a + 1; }
u64 pairs(u64 a) { struct two t = in_pair(a), u; u = in_pair(t.a); return t.a ^ t.b << 9 ^ u.a << 18 ^ in_pair(a + 1).b << 30; }
u64 memories(u64 a) { struct tri t; t = in_memory(a); a = in_taken(in_pair(a), t); return a * 7 + in_taken(in_pair(t.b), in_memory(t.a | 8)) + t.b; }
u64 wides(u64 a) { return in_high(a, ~a) ^ (u64) (in_wide(a, (u128) a << 50) >> 64); }
/* an address of its own label, each copy's another, and beside one of the caller's */
IN void *in_here(void) { void *p = &&here; asm volatile("nop"); here: asm volatile("nop"); return p; }
#ifdef __aarch64__ /* (clang calls such a one, so that both are one address) */
#define others_than(a, b) 1
#else
#define others_than(a, b) ((a) != (b))
#endif
int heres(int n) { void *a = in_here(), *b = in_here(), *c = &&mine; asm volatile("nop"); mine: asm volatile("nop"); return n + others_than(a, b) + 2 * (b != c) + 4 * (a != c) + 8 * ((u64) c - (u64) a + 300 < 600); }
/* more arguments than it names, and never asked for; a check of a format is one */
IN __attribute__((format(printf, 1, 2))) void in_check(const char *f, ...) { }
IN int in_first(int a, ...) { return a * 2; }
int further(int a) { in_check("%d %d %d %d %d %d %d %d", a, 1, a, a, a, 2, 4, note(3)); in_check("x"); return in_first(a) + in_first(a, note(a), 5); }
/* it never comes back, and is to give a number */
IN int in_never(int a) { note(a); for (;;) asm volatile("" ::: "memory"); }
int nevers(int a) { return a > 100 ? in_never(a) : a + 1; }
/* a section and a temperature of its own, a caller in a section of its own */
IN __attribute__((__section__(".text.porch"))) int in_porch(int a) { return a * 5; }
IN __attribute__((__cold__)) int in_cold(int a) { return a - 4; }
int sections(int a) { return in_porch(a) + in_cold(a); }
__attribute__((__section__(".text.attic"), __noinline__)) int attic(int *p) { in_open(); in_marks(p); return p[0]; }
/* one that every file sees, and one whose function is another file's: gnu89's extern inline */
extern inline __attribute__((__gnu_inline__, __always_inline__)) int in_gnu(int a) { return a + 8; }
__attribute__((__always_inline__)) inline int everybody(int a) { return a ^ 6; } extern int everybody(int);
int others(int a) { return in_gnu(a) * everybody(a + 1); }
/* its room on the stack is given back when it returns: it stays a function, and the unit says so */
IN int out_room(int n) { char *p = __builtin_alloca(n); int i, s = 0; for (i = 0; i < n; i++) { p[i] = i; asm volatile("" : : "r"(p) : "memory"); s += p[i]; } return s; }
int rooms(int n) { return out_room(n + 1) + out_room(n + 9); }
