/* What C says always_inline to stands in its callers, whatever its size and however often it is called; what only says inline, or nothing, does not, nor does one that calls itself,
   one with a section of its own that the caller hasn't, or one whose address is asked: that one has its own body beside. Our own writing: a laundry's machines and coins.
   nobj-with: --regs body --peep all --place-always
   nobj-opts: -fzero-call-used-regs=used-gpr
   nobj-opts-arm64: -ftrivial-auto-var-init=zero
   nobj-absent: in_[a-z]*$
   nobj-absent: big_
   nobj-absent: huge_
   nobj-symbol: folded
   nobj-symbol: ironed
   nobj-symbol: rinsed
   nobj-symbol: asked
   nobj-section: .text.cellar AX
   nobj-no-undef: missing
   nobj-mutant: place-always
   nobj-mutant: place-inline
   nobj-mutant: place-size
   nobj-mutant-arm64: place-size:nowhere
   nobj-mutant: place-section
   nobj-mutant: place-statics
   nobj-mutant: once-frame */
#define ALWAYS static inline __attribute__((always_inline))
extern int spin(int *, int), missing(int); extern int coins;
/* a memory of its own, a call, a loop, a static of its own, and a constant that decides a way: twice in one function and once in another */
ALWAYS int in_wash(int load, int heat) {
  static int runs = 3; int drum[6]; int i;
  for (i = 0; i < 6; i++) { drum[i] = load * i + heat; if (drum[i] == 77) return -runs; }
  switch (heat) { case 30: load += spin(drum, 6); break; case 60: load -= spin(drum + 1, 4) * 2; break; default: load = missing(heat); }
  runs += heat; coins += runs; return load + drum[5]; }
/* it reads and writes memory alone, and may do it nowhere but where it is asked */
ALWAYS void in_pay(int *till, int n) { *till += n; coins -= n; }
ALWAYS int in_change(const int *till) { return *till > 100 ? *till - 100 : 0; }
/* long, with calls */
ALWAYS int big_sort(int a) {
  int s = 0;
  for (int i = 0; i < 4; i++) { switch ((a + i) % 9) { case 0: s += spin(&coins, 0); break; case 1: s ^= a * 3; break; case 2: s -= i * a; break; case 3: s += a / (i + 1); break; case 4: s = s * 5 + 1; break;
    case 5: if (s > 40) s -= spin(&coins, 0) + 9; else s += 11; break; case 6: s ^= 0x55; s += a << i; break; case 7: s = -s; break; default: s += in_change(&s) + 2; } }
  return s; }
/* and longer than what --place takes: four thousand operations and more (arm64's frame has 4,096 places at most, which so many ask for: left out there) */
#ifdef __aarch64__
#define huge_count(a) (a)
#else
#define FOUR(x) x x x x
ALWAYS unsigned huge_count(unsigned a) { unsigned s = a; FOUR(FOUR(FOUR(FOUR(FOUR(s = s * 5 + a;))))) return s; }
#endif
/* the rest have their own bodies */
static inline int folded(int a) { return a * 2 + 1; }
static int ironed(int a) { return a ^ 9; }
#ifdef __aarch64__ /* (gcc refuses such a one, clang leaves the call) */
ALWAYS
#else
static
#endif
int rinsed(int n) { if (n < 2) return n; return rinsed(n - 1) * 3 + n; }
ALWAYS int asked(int a) { return a - coins % 7; }
static inline __attribute__((always_inline, section(".text.cellar"))) int cellar(int a) { return a + 40; }
int (*which(int n))(int) { return n ? asked : 0; }
int morning(int load) { int till = 90; load = in_wash(load, 30); in_pay(&till, load & 15); load += in_wash(load + 1, 60); in_pay(&till, 7); return load * 3 + in_change(&till) + folded(load); }
int evening(int load) { int s = 0; for (int i = 0; i < 3; i++) { s = s * 7 + (i ? in_wash(load + i, 60) : in_wash(load + i, 30)); if (s & 1) continue; s += big_sort(s) - asked(i); } return s + ironed(s) + rinsed(load & 7); }
int night(int load) { return big_sort(load) + big_sort(load * 5) + cellar(load) + huge_count(load) + folded(load) + ironed(load); }
