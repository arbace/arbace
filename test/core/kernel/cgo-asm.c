/* CR4b's empty asm templates (doc/core/SPEC.md §14.4, §14.10; queue task 803), a program of bin/core-kernel cgo-sample: each
   run must equal ci's. Every function here holds an asm statement whose template is empty, the only asm ci's builder takes
   (build.ae's empty-asm? and lower-asm): an optimization barrier runs nothing, and an output tied to an input is the
   assignment lower-asm makes of it, and a read-write operand of effects evaluates them (gcc's torture tests' shapes:
   bitfld-5, pr49390, pr65053-2, pr84524, 990130-1, pr85156). Machine before 803 (the ladder's M, mach.asm), plain after: the
   asm prints as nothing, its lowered statements as any other. */
#include <stdio.h>

static int calls;

static int next(void) { return ++calls; }

/* a barrier alone, with a clobber, and volatile */
static int barrier(int x) {
  int y = x * 3;
  __asm__("");
  asm volatile("" ::: "memory");
  __asm__ __volatile__("" : : : "memory", "cc");
  return y + 1;
}

/* a read-write operand ("+r", "+m"): the value left as it is */
static long rw(long x, int i) {
  long a[4] = { 1, 2, 3, 4 };
  asm("" : "+r"(x));
  asm volatile("" : "+m"(a[i & 3]));
  return x + a[i & 3];
}

/* an output tied to an input: the input's value converted to the output's type (lower-asm's set!), its effects once */
static int tied(long long v) {
  int out, k;
  asm("" : "=r"(out) : "0"(v));
  asm("" : "=r"(k) : "0"(next()));
  return out + k;
}

/* inputs alone, of no output and no effect: an empty template's barrier, nothing to evaluate. An input operand of an effect (a
   call, an assignment, ++ or --) is no barrier (777's M2: gcc evaluates it once): ci's builder refuses it and the census ranks
   it M, cgo-asm-effect.c's in_effect, judged by cgo-controls' asm-effect */
static unsigned in_only(unsigned u) {
  asm("" : : "r"(u), "r"(u + 3u));
  return u ^ 5u;
}

/* a read-write operand of effects (990130-1): lower-asm evaluates *ptr() once, an lvalue as a statement whose call and read
   the plain function keeps; and __builtin_expect's second argument evaluated, its value not used (pr85156's z++) */
static int dummy;
static int *ptr(void) { ++calls; return &dummy; }

static int effects(int z) {
  asm("" : "+r"(*ptr()));
  if (__builtin_expect(dummy == 0, z++)) return z * 10;
  return z;
}

struct bf { unsigned a : 3, b : 5; };

/* a bit-field through a barrier, as bitfld-5 */
static unsigned bits(unsigned v) {
  struct bf s = { 0, 0 };
  s.a = v;
  __asm__ volatile("" : : : "memory");
  s.b = v >> 3;
  return s.a + s.b * 8;
}

int main(void) {
  printf("barrier %d\n", barrier(5));
  printf("rw %ld %ld\n", rw(10, 2), rw(-4, 7));
  printf("tied %d calls %d\n", tied(0x100000007LL), calls);
  printf("in_only %u calls %d\n", in_only(9), calls);
  printf("bits %u\n", bits(0xabu));
  printf("effects %d calls %d\n", effects(4), calls);
  return 0;
}
