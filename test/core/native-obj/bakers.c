/* An asm statement leaves alone every register that it neither takes nor says it changes: what a loop holds in the others stays there. One it does take is given up around it, whether
   it is an operand's, one the statement says it changes, or one its text alone names. Our own writing: a bakery's ovens, trays and bells.
   nobj-with: --regs body --peep all
   nobj-mutant: asm-keeps-all
   nobj-mutant: asm-takes-all
   nobj-mutant: regs-call-past
   nobj-bytes: trays 125
   nobj-bytes-arm64: trays 132 */
extern long bell(long hour);
#ifdef __x86_64__
#define HEAT(t) __asm__ volatile("addq $3, %0" : "+r"(t))
#define SCOUR __asm__ volatile("xorl %%ebx, %%ebx\n\txorl %%r12d, %%r12d\n\tmovq %%rbx, %%r13" ::: "rbx", "r12", "r13", "cc")
#define OVEN "rbx"
#define TURN(o) __asm__ volatile("leaq 5(%0,%0), %0" : "+r"(o))
#define WEIGH(at, w) __asm__ volatile("movq %1, %0" : "=m"(at) : "r"(w))
#define SPLIT(lo, hi, w) __asm__("movq %2, %0\n\tshrq $4, %0\n\tmovq %2, %1\n\tandq $15, %1" : "=&r"(hi), "=&r"(lo) : "r"(w) : "cc")
#define LATE(h, to) __asm__ goto("testq $1, %0\n\tjne %l1" :: "r"(h) : "cc" : to)
#define RISE(o, h, to) __asm__ goto("leaq 7(%1), %0\n\ttestq $1, %0\n\tjne %l2" : "=&r"(o) : "r"(h) : "cc" : to)
#define CRUMB(o, w) __asm__ volatile("leaq 3(%1), %0" : "=b"(o) : "r"(w))
#define SWEEP(o) __asm__ volatile("movb $9, %%R12B\n\tmovzbl %%R12B, %k0" : "=r"(o) :: "r12")
#else
#define HEAT(t) __asm__ volatile("add %0, %0, #3" : "+r"(t))
#define SCOUR __asm__ volatile("mov x22, xzr\n\tmov x23, xzr\n\tmov x24, xzr\n\tmov x25, xzr" ::: "x22", "x23", "x24", "x25")
#define OVEN "x22"
#define TURN(o) __asm__ volatile("add %0, %0, %0\n\tadd %0, %0, #5" : "+r"(o))
#define WEIGH(at, w) __asm__ volatile("str %1, %0" : "=m"(at) : "r"(w))
#define SPLIT(lo, hi, w) __asm__("lsr %0, %2, #4\n\tand %1, %2, #15" : "=&r"(hi), "=&r"(lo) : "r"(w))
#define LATE(h, to) __asm__ goto("tbnz %0, #0, %l1" :: "r"(h) :: to)
#define RISE(o, h, to) __asm__ goto("add %0, %1, #7\n\ttbnz %0, #0, %l2" : "=&r"(o) : "r"(h) :: to)
#define CRUMB(o, w) do { register long by_name __asm__("x23"); __asm__ volatile("add %0, %1, #3" : "=r"(by_name) : "r"(w)); o = by_name; } while (0)
#define SWEEP(o) __asm__ volatile("mov W24, #9\n\tmov %0, X24" : "=r"(o) :: "x24")
#endif

/* takes none of them */
long trays(long n, long step) { long warm = 1, sum = 0; for (long i = 0; i < n; i++) { HEAT(warm); sum = sum * 3 + warm; __asm__ volatile("" ::: "memory"); sum += bell(i) + step; } return sum + warm; }
/* says that it changes them */
long scoured(long n, long step) { long sum = 5, odd = 2; for (long i = 0; i < n; i++) { SCOUR; sum = sum * 7 + bell(i + step); odd ^= sum; SCOUR; } return sum - odd + n * step; }
/* has one for its operand */
long ovens(long n, long step) { long sum = 0, last = 9; for (long i = 0; i < n; i++) { register long o __asm__(OVEN) = i + step; TURN(o); long got = o; sum = sum * 5 + got; last += bell(sum & 31); } return sum * 100 + last + n - step; }
/* results in memory, two of them, and one asked in a variable that a loop holds */
long scales(long n, long step) { long cell[2] = {4, 6}, lo = 0, hi = 0, sum = 1; for (long i = 0; i < n; i++) { long w = sum + i * step; WEIGH(cell[i & 1], w); SPLIT(lo, hi, w); sum = sum * 3 + lo * 10 + hi + bell(cell[0] - cell[1]); } return sum + lo + hi; }
/* two ways out */
long hours(long n, long step) { long late = 0, sum = 0; for (long h = 0; h < n; h++) { LATE(h + step, rung); sum += bell(h); continue; rung: late = late * 2 + h; sum ^= late; } return sum * 1000 + late + step; }
/* a result that both ways out give, with much held on either */
long risen(long n, long step) { long late = 1, sum = 0, last = 3; for (long h = 0; h < n; h++) { long o; RISE(o, h + step, over); sum += o * bell(h); last ^= o; continue; over: late = late * 3 + o; sum -= last; } return sum * 1000 + late * 10 + last + step; }
/* one asked by its letter or its name, one named in part and in capitals */
long swept(long n, long step) { long sum = 2, left = 4; for (long i = 0; i < n; i++) { long c, d; CRUMB(c, sum + i); SWEEP(d); sum = sum * 3 + c + d; left += bell(sum & 15) + step; } return sum * 7 + left + n; }
