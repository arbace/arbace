/* What a call leaves in x16 and x17, which the linker's way to a far callee may change: cleared before the return where a unit asks it (-fzero-call-used-regs=used-gpr), though no
   instruction of the function names them; and a function without a call has nothing of them to clear. gcc's rule, read in its objects; clang has it not, so a program of its object
   isn't asked. Our own writing: an errand. */
/* nobj-opts-arm64: -fzero-call-used-regs=used-gpr */
/* nobj-regs: body */
/* nobj-mutant: clear-call */
/* nobj-mutant: clear-routine */
extern void pour(void);
#ifdef __clang__
const int gccs_rule = 0;
#else
const int gccs_rule = 1;
#endif
long direct(long a, long b) { pour(); return a + b * 5; }
long by_way(void (*way)(void), long b) { way(); return b * 7; }
long none(long a, long b) { return a * 3 + b; }
/* a copy too long to stand in the function: the back end's own routine makes it, and uses a register more */
struct crate { char goods[1203]; };
void carried(struct crate *to, const struct crate *from) { *to = *from; }
