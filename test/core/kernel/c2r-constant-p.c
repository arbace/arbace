/* K3's c2r, __builtin_constant_p and __builtin_object_size (queue 817, K3-S4, K3-D4 (a); doc/core/K3-BRIEF.md §3: the kernel's
   test_bit, kmalloc's size classes, ilog2 and the fortify-free headers): the checker's fold, 1 only when the operand is an
   integer constant expression in C (a literal, an enumerator, sizeof, a cast or conditional of constants), else 0 (a
   variable, a const-qualified object, an inlined parameter), the operand never evaluated. Where gcc's inlining at -Os folds
   an inlined argument to 1 (KDS R8: pick's `__builtin_constant_p(n)` called with 3) ci and c2r answer 0: the kernel's two
   arms agree by contract, so only code size differs. __builtin_object_size of a pointer's object as ci's builder answers with
   FORTIFY off: -1 for types 0 and 1, 0 for 2 and 3. A string literal's address is 1 too, gcc's front end's fold at every
   level (queue 817's review, M5: gcc 15.2's fold_builtin_constant_p, gcc/builtins.cc:9156-9163; decision 51, ruled by the user
   2026-12-19, refining K3-D4 (a)). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stddef.h>

enum { SMALL = 8, LARGE = 4096 };
static const int limit = 7;
static int calls;

/* the kernel's shape: a constant arm a compiler may pick, a run-time arm otherwise, the same answer */
#define ilog2(n) (__builtin_constant_p(n) ? ((n) >= 4096 ? 12 : (n) >= 8 ? 3 : 0) : ilog2_rt(n))

static int ilog2_rt(unsigned long n) {
  int r = 0;
  calls++;
  while (n >>= 1) r++;
  return r >= 12 ? 12 : r >= 3 ? 3 : 0;
}

static inline int pick(int n) { return __builtin_constant_p(n) ? 100 + n : n; }

static int bump(int *p) { return ++*p; }

int main(void) {
  int x = 5, y = 0;
  char buf[10];
  struct { int a; char t[6]; } s;
  printf("ice %d %d %d %d %d %d\n", __builtin_constant_p(3), __builtin_constant_p(SMALL * 2 + 1), __builtin_constant_p(sizeof buf),
         __builtin_constant_p((char)300), __builtin_constant_p(1 ? 2 : x), __builtin_constant_p(-LARGE));
  printf("not %d %d %d\n", __builtin_constant_p(x), __builtin_constant_p(limit), __builtin_constant_p(x + 1));
  printf("unevaluated %d y %d\n", __builtin_constant_p(bump(&y)), y);
  /* a string literal's address: 1, gcc's -O0 meaning (builtins.cc:9156-9163, 817's M5), through a conversion to a pointer;
     another object's address 0 */
  printf("string %d %d %d %d %d\n", __builtin_constant_p("abc"), __builtin_constant_p(&"abc"[0]), __builtin_constant_p((char *)"abc"),
         __builtin_constant_p((const void *)"abc"), __builtin_constant_p(&y));
  int l1 = ilog2(LARGE), l2 = ilog2(SMALL), l3 = ilog2(x * 1000);
  printf("ilog2 %d %d %d calls %d\n", l1, l2, l3, calls);
  printf("pick %d %d\n", pick(3), pick(x));
  enum { FOLDED = __builtin_constant_p(LARGE) ? 1 : 2 };
  static const int table[] = { __builtin_constant_p(4) * 10, __builtin_constant_p(SMALL) + 5 };
  printf("folded %d table %d %d\n", FOLDED, table[0], table[1]);
  /* a pointer's object, the unknown at -O0 (c-words-roads-1224: an object's own address ci's builder folds since c-words-1224,
     as gcc -O0 does, which c2r refuses by name: test/core/kernel/c2r-object-size.c) */
  char *bp = buf, *tp = s.t;
  void *sp = &s;
  printf("objsize %zu %zu %zu %zu %d\n", __builtin_object_size(bp, 0), __builtin_object_size(sp, 1), __builtin_object_size(tp, 2),
         __builtin_object_size(bp + 2, 3), __builtin_object_size(bp, 0) == (size_t)-1);
  return 0;
}
