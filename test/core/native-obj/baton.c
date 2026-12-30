/* An argument that a function only passes on, in the register where it came in: named by no instruction, and cleared before the return where a unit asks it
   (-fzero-call-used-regs=used-gpr), for the call has used it. What it was given and doesn't hand on is left alone. gcc's rule, read in its objects; clang's isn't asked. Our own
   writing: a relay race.
   nobj-opts: -fzero-call-used-regs=used-gpr
   nobj-opts-arm64: -fzero-call-used-regs=used-gpr
   nobj-with: --regs body --peep all
   nobj-mutant: clear-passed */
#ifdef __clang__
const int gccs_rule = 0;
#else
const int gccs_rule = 1;
#endif
extern long run1(long), run2(long, long), run4(long, long, long, long); extern void cheer(long, long);
struct lane { long a[5]; };
long one(long a) { return run1(a) + 1; }
long two(long a, long b) { return run2(a, b) * 3; }
long four(long a, long b, long c, long d) { return run4(a, b, c, d) + 1; }
void shout(long a, long b) { cheer(a, b); cheer(a + 1, b); }
long by_way(long a, long b, long (*way)(long, long)) { return way(a, b) - 1; }
/* in a place that isn't its own, and beside work */
long turned(long a, long b) { return run2(b, a) ^ 5; }
long mixed(long a, long b, long c) { long s = c * 7; if (c > 2) s += run2(a, b); else s -= run1(a); return s; }
/* a copy too long to stand in the function */
struct crowd { char seats[1203]; };
void seated(struct crowd *to, const struct crowd *from) { *to = *from; }
