/* A statement that copies x30 into another register, runs `bl` to the next instruction a few times and copies x30 back (doc/core/SPEC.md §15.70): when it ends x30 is as it
   was, so neither compiler is told of it, and a function that calls nothing need not have saved it. The register it is kept in is told: as an output that nothing reads, or as a clobber by
   name. A ferry's day. `fares` and `tide` call nothing: each must find its way back by what the statement put back, and its numbers must be the same after it. `post` calls before and after, so it has
   saved x30 anyway: it asks only for another spelling. For aarch64; what is refused is in a64-lr-kept-refused.c. Arbace's own, EPL-1.0. */
/* c2r-text: "mov {landing:x}, lr" */
/* c2r-text: "mov lr, {landing:x}" */
/* c2r-text: "mov x11, x30; .rept 2; */
/* c2r-text: out("x11") _ */
/* c2r-text: "mov X30, {o0:x}" */
/* c2r-no-text: out("x30") */
/* c2r-mutant: asm-drop */
/* c2r-mutant: asm-clobber */
/* c2r-plan-mutants: asm-drop asm-clobber */
/* c2r-machine: :asm-text */
typedef unsigned long u64;

/* the fares of a crossing, each passenger's by the bench: this one calls no one */
u64 fares(const u64 *purse, u64 benches)
{
  u64 landing, sum = 0;
  for (u64 b = 0; b < benches; b++) sum += purse[b] * (b + 1);
  asm volatile("mov %[landing], lr\n\tbl . + 4\n\tbl . + 4\n\tmov lr, %[landing]" : [landing] "=&r" (landing));
  return sum ^ benches;
}

/* fourteen marks of the river's height, each moved one place on, all of them in registers while the statement runs */
struct marks { u64 a, b, c, d, e, f, g, h, i, j, k, l, m, n; };
void tide(struct marks *of)
{
  struct marks was = *of;
  asm volatile("mov x11, x30; .rept 2; .rept 2; bl .+4; .endr; bl .+4; .endr; mov x30, x11" : : : "x11");
  of->b = was.a; of->c = was.b; of->d = was.c; of->e = was.d; of->f = was.e; of->g = was.f; of->h = was.g;
  of->i = was.h; of->j = was.i; of->k = was.j; of->l = was.k; of->m = was.l; of->n = was.m; of->a = was.n;
}

/* a letter stamped on either bank: calls before and after */
static __attribute__((noinline)) u64 stamp(u64 letter, u64 ink) { return letter * 31 + ink; }
u64 post(u64 letter)
{
  void *pier;
  letter = stamp(letter, 5);
  asm volatile("mov %x0, x30\n\tbl . + 4\n\n\tmov X30, %x0" : "=r" (pier));
  return stamp(letter, 9) - 1;
}
