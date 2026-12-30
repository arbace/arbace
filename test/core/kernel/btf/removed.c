/* kbtf-1226: what the compiler removed, or dropped, and what of it stays (doc/core/BTF.md). */
struct dropped_struct { short a; }; union dropped_union { __int128 a; };
extern int dropped_proto(signed char); extern long long dropped_var;
static inline int dropped_inline(_Bool b) { double d = b; return d > 1; }
enum { never = 0 };
struct x1 { int a; }; extern struct x1 *dead_ext; struct x2 { int a; }; extern int dead_call(struct x2 *); struct x3 { int a; }; extern struct x3 *dead_in_static;
struct x4 { int a; }; extern struct x4 *live_ext; struct x5 { int a; }; struct x6 { int a; }; struct x7 { int a; }; extern struct x7 *unused_value;
static int only_dead(void) { struct x5 l = { 1 }; return dead_in_static->a + l.a; }
struct x8 { int a; }; extern struct x8 arr_in_sizeof[4]; struct x9 { int a; }; extern struct x9 addr_only;
int fr(int n) { if (never) { struct x6 m = { 2 }; n += dead_ext->a + dead_call(0) + only_dead() + m.a; } (void) unused_value; return live_ext->a + n + sizeof(arr_in_sizeof) + (&addr_only != 0); }
enum { nev = 0, always = 1 };
#define T(n) struct y##n { int a; }; extern int g##n(struct y##n *);
T(1) T(2) T(3) T(4) T(5) T(6) T(7) T(8) T(9) T(10) T(11) T(12) T(13)  T(15)  T(17)
static inline int offf(void) { return 0; }
int fold(int n) { if (nev) g1(0); if (always) g2(0); else g3(0); n += nev ? g4(0) : g5(0); n += nev && g6(0); n += always || g7(0); while (nev) g8(0); do g9(0); while (0); if (!always) { g10(0); } if (n && nev) g11(0); for (; nev;) g12(0); if (offf()) g13(0); if (sizeof(int) == 8) return g15(0); if (nev) { lab: g17(0); } if (n > 100) goto lab; return n; }
struct z1 { int a; }; extern struct z1 *later; static inline int asked(int n) { if (__builtin_constant_p(n) && n > 3) return later->a; return 0; } int ask(int n) { return asked(n); }
/* __builtin_constant_p of what acts is 0 at once, so its branch is no more; of anything else gcc asks again once it has inlined */
struct in_open { long x; }; static inline __attribute__((always_inline)) long if_open(long n, struct in_open *p) { return n * 3; }
struct in_shut { long x; }; static inline __attribute__((always_inline)) long if_shut(long n, struct in_shut *p) { return n * 5; }
struct in_shut2 { long x; }; static inline __attribute__((always_inline)) long if_shut2(long n, struct in_shut2 *p) { return n * 7; }
long acted(long n) {
  long r = __builtin_constant_p(n) ? if_open(n, 0) : 1;
  r += __builtin_constant_p(({ (void)sizeof(n); n; })) ? if_shut(n, 0) : 2;
  r += (__builtin_constant_p(({ long z = n; z; }) != 0) && n) ? if_shut2(n, 0) : 3;
  return r + (__builtin_constant_p(0 && n++) ? 1 : 2); }
