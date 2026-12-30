/* What one asm statement gives comes back in its register, and the place the compiler itself needs for a result is no memory of the function's that a guard word (-fstack-protector-strong)
   has to stand behind: no array, no local whose address is taken. Results of every width, one through a pointer, one that is an operand too, a _Bool, two results at once, one beside
   a label. Our own writing: a tailor's measures.
   nobj-opts: -fstack-protector-strong -mstack-protector-guard=global
   nobj-opts-arm64: -fstack-protector-strong
   nobj-no-line: __stack_chk
   nobj-no-line-arm64: __stack_chk
   nobj-mutant: guard-cell
   nobj-mutant: asm-ret */
#ifdef __aarch64__
#define TAKE(to, from, w) asm("mov %" w "0, %" w "1" : "=&r"(to) : "r"(from))
#define HEM(to, from) asm("add %0, %0, %1" : "+r"(to) : "r"(from))
#define FITS(to, a, b) asm("cmp %1, %2\n cset %w0, lt" : "=r"(to) : "r"(a), "r"(b) : "cc")
#define BOTH(p, q, a) asm("add %0, %2, #3\n sub %1, %2, #4" : "=&r"(p), "=&r"(q) : "r"(a))
#else
#define TAKE(to, from, w) asm("mov %1, %0" : "=&r"(to) : "r"(from))
#define HEM(to, from) asm("add %1, %0" : "+r"(to) : "r"(from) : "cc")
#define FITS(to, a, b) asm("xorl %k0, %k0\n cmp %2, %1\n setl %b0" : "=&q"(to) : "r"(a), "r"(b) : "cc")
#define BOTH(p, q, a) asm("lea 3(%2), %0\n lea -4(%2), %1" : "=&r"(p), "=&r"(q) : "r"(a))
#endif
typedef unsigned char u8; typedef unsigned short u16;
struct cloth { long ells; int price; u8 colour; signed char pattern; u16 yarn; };
long ells(long a) { long to; TAKE(to, a, ""); return to * 2; }
int price(int a) { int to; TAKE(to, a, "w"); return to - 1; }
int pattern(int a) { signed char to; signed char from = a; TAKE(to, from, "w"); return to; }
unsigned colour(int a) { u8 to; u8 from = a; TAKE(to, from, "w"); return to; }
long let_out(long a, int by) { long wide = by; HEM(a, wide); HEM(a, wide); return a; }
_Bool fits(long a, long b) { _Bool to; FITS(to, a, b); return to; }
void sew(struct cloth *c, long a) { TAKE(c->ells, a, ""); int p = (int) a; TAKE(c->price, p, "w"); u16 y = a; TAKE(c->yarn, y, "w"); }
long pair(long a) { long p, q; BOTH(p, q, a); return p * 1000 + q; }
/* the same place again and again, each time what the last one gave */
long yards(long n) { long s = 0; for (long i = 0; i < n; i++) { long to; TAKE(to, s, ""); s = to * 3 + i; } return s; }
