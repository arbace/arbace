/* What may stand on c2r's knowledge of a number's bits and span: one small function for each use of it, asked with a signed char or short
   beside a number below zero and with an unsigned long bit-field of 40 bits beside -1. One file, compiled twice:
     the functions (c2r's to translate):   FILE
     the program round them (gcc's):       -DPROGRAM FILE
   The program prints a line for each function and number: its answer, and the calls and stores it made on the way. */
#define CP(e) __builtin_constant_p(e)
#define OS(p, k) ((long)__builtin_object_size(p, k))
struct wide { unsigned long f : 40; };
struct tail { int n; char room[24]; };
extern int seen, calls;
extern char small[8], large[64];
void ext(int);
#ifndef PROGRAM
extern void bad(void) __attribute__((error("asked")));
extern void told(void) __attribute__((warning("told")));
void *take(unsigned long) __attribute__((alloc_size(1), malloc));
#define NEVER(e) do { if (e) bad(); } while (0)

/* ordinary code beside an assertion that holds: a call, a store, the arms of if and ?:, switch, loops, goto */
int a_call(short x) { if (x == -5) { ext(1); NEVER(CP(x) && x != -5); } return 0; }
int a_store(signed char x) { if (x == -5) { seen = 2; NEVER(CP(x) && x != -5); } return 0; }
int a_past(short x) { if (x != -5) return 1; NEVER(CP(x) && x != -5); ext(3); return 2; }
int a_below(signed char x) { if (x < -5) ext(4); else if (x <= -3) seen = 4; else { ext(5); NEVER(CP(x) && x == -4); } return 3; }
int a_arm(short x) { NEVER(CP(x) && x > 40000); return x == -5 ? 10 : x >= -7 ? 11 : 12; }
int a_either(signed char x) { int k = (x == -5) | (x == -6) << 1; NEVER(CP(k) && k > 3); if (k) ext(k); return k; }
int a_switch(short x) { switch (x) { case -1: ext(6); break; case -7 ... -5: seen = 7; break; case 5: return 5; default: ext(8); } NEVER(CP(x) && x > 40000); return 6; }
int a_loop(signed char x) { int n = 0; while (x < -3) { n++; x++; NEVER(CP(x) && x > -3); } return n; }
int a_goto(short x) { if (x == -5) goto out; ext(9); return 1; out: seen = 9; NEVER(CP(x) && x != -5); return 2; }
int a_flag(short x) { int is = x == -5; NEVER(CP(is) && is > 1); if (is) ext(10); return is; }
int a_copy(int n) { short x = n; if (x == -5) { ext(11); NEVER(CP(x) && x == 1); } return x; }
int a_known(short x) { if (x == -5) { NEVER(CP(x != -5) && x != -5); return 7; } return 8; }

/* the same through functions of the unit: one gcc takes in, one it does not */
static inline int in(signed char x) { if (x == -5) { ext(12); NEVER(CP(x) && x != -5); return 1; } return 2; }
int b_in(signed char x) { return in(x) + 10 * in(-5) + 100 * in(5); }
static __attribute__((noinline)) int out(short x, int y) { if (x == -5) { ext(y); NEVER(CP(y) && y > 99); return 1; } return 2; }
int b_out(short x) { return out(-5, 13) + 10 * out(x, 14); }

/* what a __builtin_constant_p is answered */
static inline int ask(short x) { if (CP(x)) return x == -5 ? 1 : 2; return x == -5 ? 1 : 2; }
int c_ask(short x) { return ask(-5) + 10 * ask(5) + 100 * ask(x); }
int c_under(short x) { int r = 0; if (x == -5) { if (CP(x)) r = x + 6; else r = 1; } return r; }
int c_plain(signed char x) { return (CP(x == -5) ? (x == -5) : (x == -5)) + 2 * (CP(-5) ? 1 : 0); }

/* an object's size, where such a number chooses the object or its length */
long d_chosen(short x) { char *p = x == -5 ? small : large; return OS(p, 0); }
long d_least(short x) { char *p = x == -5 ? small : large; return OS(p, 2); }
long d_wide(struct wide *s) { char *p = s->f == -1 ? large : small; return OS(p, 0); }
long d_wide_least(struct wide *s) { char *p = s->f == -1 ? small : large; return OS(p, 2); }
long d_under(short x) { char *p = large; if (x == -5) p = small; return OS(p, 0); }
long d_left(signed char x) { return x == -5 ? OS(small + 2, 0) : OS(large + 2, 0); }
long d_taken(short x) { char *p = take(x == -5 ? 16 : 32); return OS(p, 0); }
long d_running(short x) { char *p = take(x == -5 ? 16 : 32); return (long)__builtin_dynamic_object_size(p, 0); }
long d_wide_running(struct wide *s) { char *p = take(s->f == -1 ? 16 : 32); return (long)__builtin_dynamic_object_size(p, 0); }
static inline long room(char *p, short x) { if (x == -5) return OS(p, 0); return -OS(p, 0); }
long d_handed(short x) { return room(small, -5) + 1000 * room(large, x); }

/* an asm statement's operands: a number by itself, and the choice of a letter */
#ifdef __x86_64__
#define MOVE "movl %1, %0"
#else
#define MOVE "mov %w0, %w1"
#endif
int e_number(void) { int r; asm(MOVE : "=r"(r) : "n"((short)-5 == -5)); return r; }
int e_wide(struct wide *s) { int r; asm(MOVE : "=r"(r) : "ir"(s->f == -1)); return r; }
int e_either(short x) { int r; if (CP(x == -5)) asm(MOVE : "=r"(r) : "i"(CP(x == -5) ? x == -5 : 0)); else asm(MOVE : "=r"(r) : "r"((int)(x == -5))); return r; }
static inline int letter(signed char x) { int r; asm(MOVE : "=r"(r) : "ir"((int)x)); return r; }
int e_handed(signed char x) { return letter(-5) + 1000 * letter(x); }

/* the field of 40 bits */
int f_call(struct wide *s) { if (s->f == -1) { NEVER(CP(s->f) && s->f != -1); ext(15); } return 0; }
int f_past(struct wide *s) { if (s->f != -1) return 1; NEVER(CP(s->f) && s->f != -1); ext(16); return 2; }
int f_switch(struct wide *s) { switch (s->f) { case -1: ext(17); return 1; case 5: return 2; } return 3; }
int f_next(struct wide *s) { return (s->f + 1 == 0) + 2 * (s->f - 1 == -1) + 4 * (s->f > -2); }
int f_arms(struct wide *s) { return (1 ? -1 : s->f) == 0xffffffffffUL ? 1 : 2; }
int f_asked(struct wide *s) { return CP((1 ? -1 : s->f) == 0xffffffffffUL) ? ((1 ? -1 : s->f) == 0xffffffffffUL) + 1 : ((1 ? -1 : s->f) == 0xffffffffffUL) + 1; }
int f_bits(struct wide *s) { unsigned long n = s->f << 8; return (n >> 40 != 0) + 2 * ((s->f << 8) >> 8 == s->f); }

/* a call that gcc only warns of, and that runs: the same shape as an assertion */
#ifndef NO_TOLD
int g_told(short x) { if ((CP(x) | 1) && x == -5) told(); return 1; }
#endif
#else
int printf(const char *, ...);
void *malloc(unsigned long);
int seen, calls;
char small[8], large[64];
void ext(int n) { calls = calls * 31 + n; }
void told(void) { calls = calls * 31 + 77; }
void *take(unsigned long n) { return malloc(n); }
#define NARROW(M) M(a_call) M(a_store) M(a_past) M(a_below) M(a_arm) M(a_either) M(a_switch) M(a_loop) M(a_goto) M(a_flag) M(a_copy) M(a_known) \
  M(b_in) M(b_out) M(c_ask) M(c_under) M(c_plain) M(d_left) M(d_taken) M(d_running) M(d_handed) M(e_either) M(e_handed)
#define WIDE(M) M(d_wide_running) M(e_wide) M(f_call) M(f_past) M(f_switch) M(f_next) M(f_arms) M(f_asked) M(f_bits)
/* (the sizes last: gcc says others at -O0, and the running program's are -O2's) */
#define SIZES(M) M(d_chosen) M(d_least) M(d_under)
#define WIDE_SIZES(M) M(d_wide) M(d_wide_least)
#ifndef NO_TOLD
#define TOLD(M) M(g_told)
#else
#define TOLD(M)
#endif
long d_chosen(short), d_least(short), d_under(short), d_left(signed char), d_taken(short), d_running(short), d_handed(short), d_wide(struct wide *), d_wide_least(struct wide *), d_wide_running(struct wide *);
int a_call(short), a_store(signed char), a_past(short), a_below(signed char), a_arm(short), a_either(signed char), a_switch(short), a_loop(signed char), a_goto(short), a_flag(short), a_copy(int), a_known(short);
int b_in(signed char), b_out(short), c_ask(short), c_under(short), c_plain(signed char), e_number(void), e_wide(struct wide *), e_either(short), e_handed(signed char);
int f_call(struct wide *), f_past(struct wide *), f_switch(struct wide *), f_next(struct wide *), f_arms(struct wide *), f_asked(struct wide *), f_bits(struct wide *);
int g_told(short);
#define ROW(fn, arg, n) seen = calls = 0, r = fn(arg), printf("%s(%ld) = %ld, stored %d, calls %d\n", #fn, (long)(n), r, seen, calls);
#define N(fn) for (int i = 0; i < 9; i++) { ROW(fn, ns[i], ns[i]) }
#define W(fn) for (int i = 0; i < 5; i++) { struct wide s; s.f = ws[i]; ROW(fn, &s, ws[i]) }
int main(void) {
  static const int ns[] = {-128, -8, -7, -6, -5, -4, -1, 5, 127};
  static const long ws[] = {0, 5, 0xfffffffffe, 0xffffffffff, 0x8000000000};
  long r;
  NARROW(N) WIDE(W) TOLD(N) SIZES(N) WIDE_SIZES(W)
  printf("e_number() = %d\n", e_number());
  return 0;
}
#endif
