/* kernel-survey-1-1226 (doc/c/SPEC.md §9.1; doc/core/SPEC.md §15.59): floating objects that only memory holds in a unit without SSE's and x87's registers, as
   the kernel's options have it: gcc computes nothing with them, and refuses one alone where a register would hold it. Static ones with a
   constant for a value, an extern one, their address, their size, and the memory operands of asm statements that use the x87 by themselves.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -mno-sse -mno-mmx -mno-sse2 -mno-3dnow -mno-avx -mno-sse4a -mno-80387 */
/* c2r-mutant: fp-place */
typedef unsigned long u64;
static double big = 1234567.0, small = -0.375, third = 1.0 / 3;
static float narrow = 0.1f;
static const double fixed = 2.5e10;
extern double shared;
static double left_out;

/* three prices added up in memory, the x87 used by the statement alone, and the bytes of what they make */
static float bill;
unsigned total(void) {
  asm("fldl %1\n\tfaddl %2\n\tfadds %3\n\tfstps %0" : "=m" (bill) : "m" (small), "m" (big), "m" (narrow));
  return *(unsigned *)&bill;
}
/* a floating object written by a statement, and one read and written */
u64 written(int k) {
  asm("fninit\n\tfildl %1\n\tfstpl %0\n\tfwait" : "=m" (left_out) : "m" (k));
  asm("fninit\n\tfldl %0\n\tfaddl %1\n\tfstpl %0\n\tfwait" : "+m" (shared) : "m" (left_out));
  return *(u64 *)&shared;
}
/* the bytes each one has */
u64 bits(int which) {
  switch (which) {
  case 0: return *(u64 *)&big;
  case 1: return *(u64 *)&small;
  case 2: return *(u64 *)&third;
  case 3: return *(unsigned *)&narrow;
  case 4: return *(const u64 *)&fixed;
  case 5: return *(u64 *)&left_out;
  }
  return sizeof big * 10 + sizeof(narrow);
}
void *where(void) { return &shared; }
