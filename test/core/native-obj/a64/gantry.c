/* Our own writing (a64-unwind-1231): the table that says how to leave each function from any of its instructions (.eh_frame), asked by the options; x86-64's is gangway.c. A gantry's work: several ways out of one
   function, with code behind them; registers that the caller keeps; more arguments than registers; room taken while the function runs; a frame past an instruction's reach; the guard word __stack_chk_guard
   (__stack_chk_fail behind the last way out); a function that calls nothing and has no record of its frame; ways back that are signed. The judge walks every instruction of the object against its
   table (unwind/walk.py), then has the program run a step at a time against it (unwind/steps-arm64.c). */
/* nobj-opts-arm64: -fno-unwind-tables -fasynchronous-unwind-tables -fstack-protector-strong -mbranch-protection=pac-ret */
/* nobj-ours: -fzero-call-used-regs=used-gpr */
/* nobj-with: --frame-max 20000 */
/* nobj-regs: body */
/* nobj-mutant-arm64: unwind-offset */
/* nobj-mutant-arm64: unwind-frame */
/* nobj-mutant-arm64: unwind-out */
/* nobj-mutant-arm64: unwind-back */
/* nobj-mutant-arm64: unwind-late */
/* nobj-mutant-arm64: unwind-signed */
/* nobj-mutant-arm64: unwind-none */
long tally(long), swing(long, long, long, long, long, long, long, long, long, long); void *memset(void *, int, unsigned long);
static long bell; static struct crate { long rows[40]; } yard[3];
/* ways out, each its own, with code behind it */
long shift(long gear, long load) {
  switch (gear) {
    case 0: return tally(load) + 1;
    case 1: return 40;
    case 2: if (load < 3) return tally(2); bell++; return load - 3;
    case 3: for (long i = 0; i < load; i++) if (tally(i) & 4) return i * 10; break;
    case 4: bell += tally(bell); return bell;
  }
  return gear < 0 ? -tally(-gear) : 9; }
/* what the caller keeps: totals held over calls */
long manifest(long cars, long vans, long bikes) { long due = 0, seen = 0; for (long i = 0; i < cars; i++) { due += tally(i) * vans; seen ^= due + tally(bikes); if (seen < 0) return due; } return due * 3 + seen + bikes; }
long hoist(long w) { return swing(w, 2, 3, w + 4, 5, 6, w ^ 7, 8, w, 9) + swing(1, w, 1, w, 1, w, 1, w, 2, w); }
long spread(long n) { char *mats = __builtin_alloca(n); memset(mats, 3, n); long s = 0; for (long i = 0; i < n; i++) s += mats[i]; return s + tally(n); }
/* a frame past the reach of a pair's store, and of an instruction's number */
long stack(long n) { long bays[70]; for (long i = 0; i < 70; i++) bays[i] = i * n; return bays[n] + tally(bays[69]); }
long tower(long n) { long bays[1200]; for (long i = 0; i < 1200; i += 7) bays[i] = i ^ n; return bays[n * 7] + tally(bays[1197]); }
/* nothing called: no record of the frame; with memory of its own, with registers it gives back */
long lever(long a, long b) { return a * b + 3; }
long rack(long n) { volatile long pegs[6]; for (long i = 0; i < 6; i++) pegs[i] = n + i; if (n & 1) return pegs[2]; return pegs[5] * n; }
long gears(long a, long b, long c, long d) { long s = 0; for (long i = 0; i < a; i++) for (long j = 0; j < b; j++) { long p = i * c + d, q = j * d + c, r = p ^ q, t = p + q; for (long k = 0; k < 3; k++) { s += r * k + t; r += p; t ^= q; } } return s; }
/* a statement with registers of its own, one that may go on elsewhere */
long lashed(long a, long b) { long r; __asm__ volatile("ldr xzr, [%0]" : : "r"((unsigned long)&tally & -8ul) : "memory"); __asm__("add %0, %1, %2, lsl #1" : "=r"(r) : "r"(a), "r"(b));
  __asm__ goto("tbnz %0, #63, %l[slack]" : : "r"(r) : "cc" : slack); return tally(r); slack: return -r; }
long bollards(long a) { long r, b = a + 1, c = a + 2, d = a + 3; __asm__("mov %0, xzr\n add %0, %0, %1\n add %0, %0, %2, lsl #1\n add %0, %0, %3, lsl #2\n add %0, %0, %4, lsl #3" : "=&r"(r) : "r"(a), "r"(b), "r"(c), "r"(d)
  : "x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15"); return r * tally(1); }
long moved(int from, int to) { yard[to] = yard[from]; yard[to].rows[from] += 2; return yard[to].rows[39] + yard[to].rows[from]; }
void loaded(int d, long v) { for (int i = 0; i < 40; i++) yard[d].rows[i] = v * i; }
/* a jump to one of a table's labels */
long dial(long k) { static void *const at[] = { &&one, &&two, &&three }; goto *at[k % 3]; one: return tally(k); two: k += 5; three: return k * 2; }
__attribute__((noinline)) static long lamp(long v) { return v + 1; }
long (*lit(int k))(long) { return k ? lamp : tally; }
void idle(void) {}
