/* CR4b's frame builtins taken plain (doc/core/SPEC.md §14.4, CR4b-Q18 and Q19; queue task 822), a program of bin/core-kernel
   cgo-sample: each run must equal ci's. The census's largest machine class over C's torture lists after varargs and empty
   asm was :frame-builtin (38 functions, 33 of them by it alone): alloca and the frame's queries, as ci's builder lowers them
   (build.ae's builtin-call). alloca is ci's AllocaT, the bytes below the function's frame on the thread's C stack (16-aligned,
   freed when the function returns), so the frames below are at ci's addresses; __builtin_frame_address is the frame's base,
   ci's (fp 0); __builtin_return_address is ci's constant 0 (ci's machine has no return address; gcc gives a code address:
   ci's own deviation, a run of ci's prints 0). Machine before 822 (census :frame-builtin), P1 after (:alloca,
   :frame-address). The torture tests' shapes: alloca-1, pr36321, pr86528, 20070824-1, frame-address, 20010122-1 (alloca
   declared: a call of it the builtin all the same), 20030811-1, pr17377. The raiser's faults alloca-size, frame-address and
   return-address (cgo-controls) break it. */
#include <stdio.h>
#include <string.h>

struct S { int a; long b; };

static long depth_of(const char *p) {
  char here = 0;
  return (long)(p - &here);
}

/* two blocks: their distance is the second's size rounded to 16, its alignment 16 */
static long two_blocks(int n) {
  char *a = __builtin_alloca(24);
  char *b = __builtin_alloca(n);
  memset(b, 'x', n);
  a[0] = b[n - 1];
  return (long)(a - b) * 100 + (((unsigned long)b & 15) == 0) * 10 + (a[0] == 'x');
}

/* a block a callee's frame lies below: its locals' addresses are ci's */
static long below(void) {
  char *p = __builtin_alloca(40);
  strcpy(p, "frame");
  return depth_of(p) * 10 + (int)strlen(p);
}

/* a struct in an alloca block, then an empty alloca (pr36321) */
static int in_block(int v) {
  struct S *s = (struct S *)__builtin_alloca(sizeof *s);
  char *z = __builtin_alloca(0);
  s->a = v;
  s->b = v * 2L;
  return s->a + (int)s->b + ((char *)s - z > 0);
}

/* alloca in a loop: each block freed only when the function returns */
static long looped(int k) {
  char *first = 0, *last = 0;
  int i;
  for (i = 0; i < k; i++) {
    last = __builtin_alloca(16);
    if (!first) first = last;
  }
  return (long)(first - last);
}

/* alloca declared (20010122-1's prototype): a call of it is the builder's builtin all the same */
void *alloca(__SIZE_TYPE__);
static long declared(int n) {
  char *p = alloca(n);
  char *q = alloca(8);
  return (long)(p - q);
}

/* the frame's address against a local's (frame-address.c's check) */
static long frame_of(void) {
  int local = 7;
  char *f = __builtin_frame_address(0);
  return (long)(f - (char *)&local) * 10 + local;
}

/* the frame's address of a caller against its callee's */
static long nested_frames(void) {
  char *f = __builtin_frame_address(0);
  return (long)(f - (char *)__builtin_alloca(8)) + frame_of();
}

/* a return address (20030811-1's shapes): ci's is crt.LabelBase - 1, never 0 as gcc's */
static int i1;
static long return_only(void) {
  long long a = (long long)__builtin_return_address(0);
  i1 = (int)a;
  return (long)__builtin_return_address(0) + i1;
}

int main(void) {
  printf("two_blocks %ld %ld\n", two_blocks(40), two_blocks(3));
  printf("below %ld in_block %d looped %ld declared %ld\n", below(), in_block(5), looped(4), declared(20));
  printf("frame_of %ld nested %ld return_only %ld\n", frame_of(), nested_frames(), return_only());
  return 0;
}
