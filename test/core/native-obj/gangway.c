/* Our own writing (cfi-1229): the table that says how to leave each function from any of its instructions (.eh_frame), asked by the options. A ferry's landing stage: several ways
   ashore out of one function, with code behind them; registers that the caller keeps; more arguments than registers; room taken while the function runs; statements that move the
   stack's pointer; a guard word (__stack_chk_fail behind the last way out); a copy too long to be made in place. The judge walks every instruction of the object against its table (unwind/walk.py), then runs the program a step at a
   time against it (unwind/steps.c). */
/* nobj-opts: -fno-unwind-tables -fasynchronous-unwind-tables -fstack-protector-strong -fzero-call-used-regs=used-gpr */
/* nobj-regs: body */
/* nobj-unwind-gcc-not: lashed */
/* nobj-mutant: unwind-offset */
/* nobj-mutant: unwind-frame */
/* nobj-mutant: unwind-out */
/* nobj-mutant: unwind-back */
/* nobj-mutant: unwind-late */
/* nobj-mutant: unwind-none */
long toll(long), crane(long, long, long, long, long, long, long, long); void *memset(void *, int, unsigned long);
static long horn; static struct deck { long lanes[40]; } decks[3];
/* ways ashore, each its own, with code behind it */
long ashore(long gate, long crowd) {
  switch (gate) {
    case 0: return toll(crowd) + 1;
    case 1: return 40;
    case 2: if (crowd < 3) return toll(2); horn++; return crowd - 3;
    case 3: for (long i = 0; i < crowd; i++) if (toll(i) & 4) return i * 10; break;
    case 4: horn += toll(horn); return horn;
  }
  return gate < 0 ? -toll(-gate) : 9; }
/* what the caller keeps: totals held over calls */
long manifest(long cars, long vans, long bikes) { long due = 0, seen = 0; for (long i = 0; i < cars; i++) { due += toll(i) * vans; seen ^= due + toll(bikes); if (seen < 0) return due; } return due * 3 + seen + bikes; }
long hoist(long w) { return crane(w, 2, 3, w + 4, 5, 6, w ^ 7, 8) + crane(1, w, 1, w, 1, w, 1, w); }
long spread(long n) { char *mats = __builtin_alloca(n); memset(mats, 3, n); long s = 0; for (long i = 0; i < n; i++) s += mats[i]; return s + toll(n); }
/* statements that take a word of the stack and give it back, one that may go on elsewhere */
long lashed(long a, long b) { long r; __asm__("pushq %1; pushq %2; popq %0; addq (%%rsp), %0; leaq 8(%%rsp), %%rsp" : "=&r"(r) : "r"(a), "r"(b) : "cc", "memory");
  __asm__ goto("testq %0, %0; js %l[slack]" : : "r"(r) : "cc" : slack); return toll(r); slack: return -r; }
/* a register that a statement changes and the caller keeps */
long bollards(long a) { long r; __asm__("movq %1, %%rbx; addq $5, %%rbx; movq %%rbx, %0" : "=r"(r) : "r"(a) : "rbx", "cc"); return r * toll(1); }
long moved(int from, int to) { decks[to] = decks[from]; decks[to].lanes[from] += 2; return decks[to].lanes[39] + decks[to].lanes[from]; }
void loaded(int d, long v) { for (int i = 0; i < 40; i++) decks[d].lanes[i] = v * i; }
__attribute__((noinline)) static long lamp(long v) { return v + 1; }
long (*lit(int k))(long) { return k ? lamp : toll; }
void idle(void) {}
