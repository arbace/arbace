/* A statement that copies x30 into another register, runs `bl` to the next instruction or nothing at all, and copies x30 back (doc/core/SPEC.md §15.70): when it ends x30 is as it was, so neither compiler is told of
   it, and a function that calls nothing need not have saved it. The register it is kept in is told: as an output that nothing reads, or as a clobber by name. Stepping stones over a brook, each `bl` a step on the
   spot. `low` and `turned` call nothing: each must find its way back by what the statement put back, and its numbers must be the same after it. `over` calls before and after, so it has saved x30 anyway: it asks only for
   another spelling. For aarch64; what is refused is in a64-lr-kept-refused.c. Arbace's own. */
/* c2r-text: "mov {bank:x}, lr" */
/* c2r-text: "mov lr, {bank:x}" */
/* c2r-text: "mov x12, x30; .rept 3; */
/* c2r-text: out("x12") _ */
/* c2r-text: "mov X30, {o0:x}" */
/* c2r-no-text: out("x30") */
/* c2r-mutant: asm-drop */
/* c2r-mutant: asm-clobber */
/* c2r-plan-mutants: asm-drop asm-clobber */
/* c2r-machine: :asm-text */
typedef unsigned long u64;

/* how much water stands over the stones that are lower than the brook is deep */
u64 low(const u64 *stone, u64 stones, u64 deep)
{
  u64 bank, water = 0;
  while (stones--) if (stone[stones] < deep) water += deep - stone[stones];
  asm volatile("mov %[bank], lr\n\tbl . + 4\n\tmov lr, %[bank]" : [bank] "=&r" (bank));
  return water * deep;
}

/* fourteen stones laid the other way round, the way back begins with the last; all of them are in registers while the statement runs */
struct way { u64 a, b, c, d, e, f, g, h, i, j, k, l, m, n; };
void turned(struct way *of)
{
  struct way was = *of;
  asm volatile("mov x12, x30; .rept 3; nop; .endr; bl .+4; mov x30, x12" : : : "x12");
  of->a = was.n; of->b = was.m; of->c = was.l; of->d = was.k; of->e = was.j; of->f = was.i; of->g = was.h;
  of->h = was.g; of->i = was.f; of->j = was.e; of->k = was.d; of->l = was.c; of->m = was.b; of->n = was.a;
}

/* a leap before the statement and one after */
static __attribute__((noinline)) u64 leap(u64 at, u64 far) { return (at ^ far) + (at >> 1); }
u64 over(u64 at)
{
  void *rest;
  at = leap(at, 6);
  asm volatile("mov %x0, x30\n\n\tmov X30, %x0" : "=r" (rest));
  return leap(at, 11) * 2;
}
