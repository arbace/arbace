/* c-volatile-1222 (doc/core/SPEC.md §12.11): the kernel's READ_ONCE and WRITE_ONCE, and a volatile member, in an object: rustc
   optimizes it, so a plain access in a loop that waits is read once and the wait never ends (the harness's handler ends it). */
/* c2r-mutant: volatile-plain */
/* c2r-mutant: volatile-bytes */
/* c2r-text: core::ptr::read_volatile( */
/* c2r-text: core::ptr::write_volatile( */
/* c2r-text: c2r_vget_S__ready(core::ptr::read_volatile( */
/* c2r-text: core::ptr::write_volatile(c2r_p */
/* c2r-no-text: S_set_ready(core::ptr::read_volatile( */
#define READ_ONCE(x) (*(const volatile __typeof__(x) *)&(x))
#define WRITE_ONCE(x, v) (*(volatile __typeof__(x) *)&(x) = (v))
struct S { int turns; volatile unsigned ready : 1, more : 7; volatile long seen; };
int stop;
struct S state;
/* an anonymous member's qualifier, a pointer read on the way of a chain, a bit-field of a word written while a handler reads it */
struct A { volatile struct { int flag; unsigned bit : 2; }; struct A *volatile next; int z; } an, an2;
volatile struct R { unsigned a : 20, b : 12; } reg;
volatile int sum;
int wait_stop(void) { int n = 0; while (!READ_ONCE(stop)) n |= 1; WRITE_ONCE(stop, 2); return n; }
long wait_seen(struct S *s) { long a = s->seen; while (s->seen == a) ; return s->seen - a; }
int raise_ready(struct S *s) { s->ready = 1; s->more = 100; return s->ready + s->more; }
long post(volatile long *p) { return (*p)++; }
int wait_flag(void) { while (!an.flag) ; return an.flag; }
int wait_bit(struct A *p) { while (!p->bit) ; return p->bit; }
int wait_next(struct A *p) { while (!p->next->z) ; return p->next->z; }
void set_reg(int v) { reg.a = v; }
int add_sum(int a, int b) { return __builtin_add_overflow(a, b, &sum); }
