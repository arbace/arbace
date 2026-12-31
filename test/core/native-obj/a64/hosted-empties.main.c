/* Our own writing: the caller of a64/hosted-empties.c. */
#include <stdio.h>
#include <string.h>
struct none { }; struct nones { struct none e[3]; };
struct flat { float f; int n[0]; }; struct before { int n[0]; float f; }; struct empty { float f; struct none e; }; struct broken { float a; int : 0; float b; };
struct tail { float f; float t[]; }; struct other { float f; int t[]; }; struct two { double a, b; long n[0]; }; struct between { float a; struct none e; float b; };
struct own { float f; float n[0]; }; struct row { float a; struct nones x; float b; }; struct last { double a; char : 0; }; struct wide { float f; long double q[0]; };
struct nest { struct { float x; int n[0]; } a, b; }; union either { float f; int n[0]; }; union neither { float f; struct none e; }; struct deep { float f; struct { int n[0]; } z; };
struct parts { _Complex float c; double n[0]; }; struct within { struct { _Complex double c[1]; int n[0]; } s; long n[0]; };
union choice { _Complex float c; int n[0]; }; struct both { _Complex float c, d; int n[0]; }; struct open { _Complex float c; int t[]; }; struct apart { float a; float __attribute__((aligned(8))) b; }; struct quads { long double q; long double n[0]; };
struct flat a_flat(int, struct flat, double, struct flat, int); int av_flat(int, ...); void b_flat(void);
struct before a_before(int, struct before, double, struct before, int); int av_before(int, ...); void b_before(void);
struct empty a_empty(int, struct empty, double, struct empty, int); int av_empty(int, ...); void b_empty(void);
struct broken a_broken(int, struct broken, double, struct broken, int); int av_broken(int, ...); void b_broken(void);
struct tail a_tail(int, struct tail, double, struct tail, int); void b_tail(void);
struct other a_other(int, struct other, double, struct other, int); void b_other(void);
struct two a_two(int, struct two, double, struct two, int); int av_two(int, ...); void b_two(void);
struct between a_between(int, struct between, double, struct between, int); int av_between(int, ...); void b_between(void);
struct own a_own(int, struct own, double, struct own, int); int av_own(int, ...); void b_own(void);
struct row a_row(int, struct row, double, struct row, int); int av_row(int, ...); void b_row(void);
struct last a_last(int, struct last, double, struct last, int); int av_last(int, ...); void b_last(void);
struct wide a_wide(int, struct wide, double, struct wide, int); int av_wide(int, ...); void b_wide(void);
struct nest a_nest(int, struct nest, double, struct nest, int); int av_nest(int, ...); void b_nest(void);
union either a_either(int, union either, double, union either, int); int av_either(int, ...); void b_either(void);
union neither a_neither(int, union neither, double, union neither, int); int av_neither(int, ...); void b_neither(void);
union choice a_choice(int, union choice, double, union choice, int); int av_choice(int, ...); void b_choice(void);
struct deep a_deep(int, struct deep, double, struct deep, int); int av_deep(int, ...); void b_deep(void);
struct parts a_parts(int, struct parts, double, struct parts, int); int av_parts(int, ...); void b_parts(void);
struct within a_within(int, struct within, double, struct within, int); int av_within(int, ...); void b_within(void);
struct both a_both(int, struct both, double, struct both, int); int av_both(int, ...); void b_both(void);
struct open a_open(int, struct open, double, struct open, int); void b_open(void);
struct apart a_apart(int, struct apart, double, struct apart, int); int av_apart(int, ...); void b_apart(void);
struct quads a_quads(int, struct quads, double, struct quads, int); int av_quads(int, ...); void b_quads(void);
void show(const char *what, const void *p, unsigned long n) { const unsigned char *q = p; printf("%s", what); while (n--) printf(" %02x", *q++); puts(""); }
void fill(void *p, unsigned long n, int k) { float f[8]; for (int i = 0; i < 8; i++) f[i] = k + i / 4.0f; memset(p, 0, n); memcpy(p, f, n > 32 ? 32 : n); }
void note(int k) { printf("%d\n", k); }
struct flat c_flat(int k, struct flat v, double d, struct flat w, int l) { show("flat", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_flat(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct flat v = __builtin_va_arg(l, struct flat); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("flat", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_flat(void) { struct flat a, b, c; fill(&a, sizeof a, 1); fill(&b, sizeof b, 3); c = a_flat(0, a, 0.5, b, 9); show("r", &c, sizeof c); note(av_flat(0, a, 0.25, 20)); }
struct before c_before(int k, struct before v, double d, struct before w, int l) { show("before", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_before(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct before v = __builtin_va_arg(l, struct before); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("before", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_before(void) { struct before a, b, c; fill(&a, sizeof a, 6); fill(&b, sizeof b, 8); c = a_before(1, a, 1.5, b, 10); show("r", &c, sizeof c); note(av_before(1, a, 1.25, 21)); }
struct empty c_empty(int k, struct empty v, double d, struct empty w, int l) { show("empty", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_empty(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct empty v = __builtin_va_arg(l, struct empty); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("empty", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_empty(void) { struct empty a, b, c; fill(&a, sizeof a, 11); fill(&b, sizeof b, 13); c = a_empty(2, a, 2.5, b, 11); show("r", &c, sizeof c); note(av_empty(2, a, 2.25, 22)); }
struct broken c_broken(int k, struct broken v, double d, struct broken w, int l) { show("broken", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_broken(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct broken v = __builtin_va_arg(l, struct broken); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("broken", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_broken(void) { struct broken a, b, c; fill(&a, sizeof a, 16); fill(&b, sizeof b, 18); c = a_broken(3, a, 3.5, b, 12); show("r", &c, sizeof c); note(av_broken(3, a, 3.25, 23)); }
struct tail c_tail(int k, struct tail v, double d, struct tail w, int l) { show("tail", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
static void m_tail(void) { struct tail a, b, c; fill(&a, sizeof a, 21); fill(&b, sizeof b, 23); c = a_tail(4, a, 4.5, b, 13); show("r", &c, sizeof c);  }
struct other c_other(int k, struct other v, double d, struct other w, int l) { show("other", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
static void m_other(void) { struct other a, b, c; fill(&a, sizeof a, 26); fill(&b, sizeof b, 28); c = a_other(5, a, 5.5, b, 14); show("r", &c, sizeof c);  }
struct two c_two(int k, struct two v, double d, struct two w, int l) { show("two", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_two(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct two v = __builtin_va_arg(l, struct two); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("two", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_two(void) { struct two a, b, c; fill(&a, sizeof a, 31); fill(&b, sizeof b, 33); c = a_two(6, a, 6.5, b, 15); show("r", &c, sizeof c); note(av_two(6, a, 6.25, 26)); }
struct between c_between(int k, struct between v, double d, struct between w, int l) { show("between", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_between(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct between v = __builtin_va_arg(l, struct between); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("between", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_between(void) { struct between a, b, c; fill(&a, sizeof a, 36); fill(&b, sizeof b, 38); c = a_between(7, a, 7.5, b, 16); show("r", &c, sizeof c); note(av_between(7, a, 7.25, 27)); }
struct own c_own(int k, struct own v, double d, struct own w, int l) { show("own", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_own(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct own v = __builtin_va_arg(l, struct own); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("own", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_own(void) { struct own a, b, c; fill(&a, sizeof a, 41); fill(&b, sizeof b, 43); c = a_own(8, a, 8.5, b, 17); show("r", &c, sizeof c); note(av_own(8, a, 8.25, 28)); }
struct row c_row(int k, struct row v, double d, struct row w, int l) { show("row", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_row(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct row v = __builtin_va_arg(l, struct row); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("row", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_row(void) { struct row a, b, c; fill(&a, sizeof a, 46); fill(&b, sizeof b, 48); c = a_row(9, a, 9.5, b, 18); show("r", &c, sizeof c); note(av_row(9, a, 9.25, 29)); }
struct last c_last(int k, struct last v, double d, struct last w, int l) { show("last", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_last(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct last v = __builtin_va_arg(l, struct last); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("last", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_last(void) { struct last a, b, c; fill(&a, sizeof a, 51); fill(&b, sizeof b, 53); c = a_last(10, a, 10.5, b, 19); show("r", &c, sizeof c); note(av_last(10, a, 10.25, 30)); }
struct wide c_wide(int k, struct wide v, double d, struct wide w, int l) { show("wide", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_wide(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct wide v = __builtin_va_arg(l, struct wide); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("wide", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_wide(void) { struct wide a, b, c; fill(&a, sizeof a, 56); fill(&b, sizeof b, 58); c = a_wide(11, a, 11.5, b, 20); show("r", &c, sizeof c); note(av_wide(11, a, 11.25, 31)); }
struct nest c_nest(int k, struct nest v, double d, struct nest w, int l) { show("nest", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_nest(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct nest v = __builtin_va_arg(l, struct nest); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("nest", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_nest(void) { struct nest a, b, c; fill(&a, sizeof a, 61); fill(&b, sizeof b, 63); c = a_nest(12, a, 12.5, b, 21); show("r", &c, sizeof c); note(av_nest(12, a, 12.25, 32)); }
union either c_either(int k, union either v, double d, union either w, int l) { show("either", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_either(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); union either v = __builtin_va_arg(l, union either); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("either", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_either(void) { union either a, b, c; fill(&a, sizeof a, 66); fill(&b, sizeof b, 68); c = a_either(13, a, 13.5, b, 22); show("r", &c, sizeof c); note(av_either(13, a, 13.25, 33)); }
union neither c_neither(int k, union neither v, double d, union neither w, int l) { show("neither", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_neither(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); union neither v = __builtin_va_arg(l, union neither); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("neither", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_neither(void) { union neither a, b, c; fill(&a, sizeof a, 71); fill(&b, sizeof b, 73); c = a_neither(14, a, 14.5, b, 23); show("r", &c, sizeof c); note(av_neither(14, a, 14.25, 34)); }
union choice c_choice(int k, union choice v, double d, union choice w, int l) { show("choice", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_choice(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); union choice v = __builtin_va_arg(l, union choice); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("choice", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_choice(void) { union choice a, b, c; fill(&a, sizeof a, 76); fill(&b, sizeof b, 78); c = a_choice(15, a, 15.5, b, 24); show("r", &c, sizeof c); note(av_choice(15, a, 15.25, 35)); }
struct deep c_deep(int k, struct deep v, double d, struct deep w, int l) { show("deep", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_deep(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct deep v = __builtin_va_arg(l, struct deep); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("deep", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_deep(void) { struct deep a, b, c; fill(&a, sizeof a, 81); fill(&b, sizeof b, 83); c = a_deep(16, a, 16.5, b, 25); show("r", &c, sizeof c); note(av_deep(16, a, 16.25, 36)); }
struct parts c_parts(int k, struct parts v, double d, struct parts w, int l) { show("parts", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_parts(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct parts v = __builtin_va_arg(l, struct parts); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("parts", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_parts(void) { struct parts a, b, c; fill(&a, sizeof a, 86); fill(&b, sizeof b, 88); c = a_parts(17, a, 17.5, b, 26); show("r", &c, sizeof c); note(av_parts(17, a, 17.25, 37)); }
struct within c_within(int k, struct within v, double d, struct within w, int l) { show("within", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_within(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct within v = __builtin_va_arg(l, struct within); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("within", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_within(void) { struct within a, b, c; fill(&a, sizeof a, 91); fill(&b, sizeof b, 93); c = a_within(18, a, 18.5, b, 27); show("r", &c, sizeof c); note(av_within(18, a, 18.25, 38)); }
struct both c_both(int k, struct both v, double d, struct both w, int l) { show("both", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_both(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct both v = __builtin_va_arg(l, struct both); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("both", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_both(void) { struct both a, b, c; fill(&a, sizeof a, 96); fill(&b, sizeof b, 98); c = a_both(19, a, 19.5, b, 28); show("r", &c, sizeof c); note(av_both(19, a, 19.25, 39)); }
struct open c_open(int k, struct open v, double d, struct open w, int l) { show("open", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
static void m_open(void) { struct open a, b, c; fill(&a, sizeof a, 101); fill(&b, sizeof b, 103); c = a_open(20, a, 20.5, b, 29); show("r", &c, sizeof c);  }
struct apart c_apart(int k, struct apart v, double d, struct apart w, int l) { show("apart", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_apart(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct apart v = __builtin_va_arg(l, struct apart); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("apart", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_apart(void) { struct apart a, b, c; fill(&a, sizeof a, 106); fill(&b, sizeof b, 108); c = a_apart(21, a, 21.5, b, 30); show("r", &c, sizeof c); note(av_apart(21, a, 21.25, 41)); }
struct quads c_quads(int k, struct quads v, double d, struct quads w, int l) { show("quads", &v, sizeof v); show("w", &w, sizeof w); show("d", &d, sizeof d); note(k * 100 + l); return k & 1 ? v : w; }
int cv_quads(int k, ...) { __builtin_va_list l; __builtin_va_start(l, k); struct quads v = __builtin_va_arg(l, struct quads); double d = __builtin_va_arg(l, double); int j = __builtin_va_arg(l, int); __builtin_va_end(l); show("quads", &v, sizeof v); show("d", &d, sizeof d); note(j); return k + j; }
static void m_quads(void) { struct quads a, b, c; fill(&a, sizeof a, 111); fill(&b, sizeof b, 113); c = a_quads(22, a, 22.5, b, 31); show("r", &c, sizeof c); note(av_quads(22, a, 22.25, 42)); }
int main(void) { m_flat(); b_flat(); m_before(); b_before(); m_empty(); b_empty(); m_broken(); b_broken(); m_tail(); b_tail(); m_other(); b_other(); m_two(); b_two(); m_between(); b_between(); m_own(); b_own(); m_row(); b_row(); m_last(); b_last(); m_wide(); b_wide(); m_nest(); b_nest(); m_either(); b_either(); m_neither(); b_neither(); m_choice(); b_choice(); m_deep(); b_deep(); m_parts(); b_parts(); m_within(); b_within(); m_both(); b_both(); m_open(); b_open(); m_apart(); b_apart(); m_quads(); b_quads(); return 0; }
