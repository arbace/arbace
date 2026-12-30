/* A function that has no memory of its own is guarded (-fstack-protector-strong) when one that stands in it (--place-always) has an array, two of them deep too; one in which nothing
   but an asm statement's result stands isn't. Our own writing: a traveller's suitcase.
   nobj-opts: -fstack-protector-strong -mstack-protector-guard=global -fzero-call-used-regs=used-gpr
   nobj-opts-arm64: -fstack-protector-strong -fzero-call-used-regs=used-gpr
   nobj-with: --regs body --peep all --place-always
   nobj-absent: in_
   nobj-no-call: empty __stack_chk_fail
   nobj-mutant: guard-placed
   nobj-mutant: guard-unread */
#define ALWAYS static inline __attribute__((always_inline))
extern unsigned long __stack_chk_guard;
extern long lift(const char *, long);
ALWAYS long in_pack(const char *things, long n) { char room[16] = { 0 }; for (long i = 0; i < n; i++) room[i] = things[i]; return lift(room, 16); }
ALWAYS long in_sort(const char *things, long n) { return in_pack(things + 1, n) * 2; }
ALWAYS long in_shut(long a) { long to;
#ifdef __aarch64__
  asm("add %0, %1, #5" : "=r"(to) : "r"(a));
#else
  asm("lea 5(%1), %0" : "=r"(to) : "r"(a));
#endif
  return to; }
long summer(const char *things, long n) { return in_pack(things, n) + 1; }
long winter(const char *things, long n) { return in_sort(things, n) - 1; }
long empty(long a) { return in_shut(a) * 3 + in_shut(a ^ 1); }
/* nobj-no-steps: its program sets a handler of SIGABRT, for which musl blocks every signal, a step's too */
