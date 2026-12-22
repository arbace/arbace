/* Queue 811 (review 783's L4): the statics of no name of their own, each kind, named by their place (arbace.c.build's
   place-name): file-scope compound literals (origin's, nums'), the temporaries of two static initializers (z's, u's), a
   static local, three block-scope statics of one name in one function (shadows), a nested function's static (inner's), a
   static compound literal in a function (lit's). c.judge-test's static-names-by-place builds it in two processes, the
   second after other allocations, and requires the same node program, its names these places. */
struct pt { int x, y; };
union num { int i; float f; };
struct pt *origin = &(struct pt){0, 0};
static int *nums = (int[]){1, 2, 3};
double _Complex z = 1.0 + 2.0 * __builtin_complex(0.0, 1.0);
union num u = (union num)3;
static int counter(void) { static int n; return ++n; }
static int shadows(void) {
  static int n = 5;
  int r = n++;
  { static int n = 7; r += n++; }
  { static int n = 9; r += n++; }
  return r;
}
int outer(int a) {
  int inner(int b) { static int calls; calls++; return a + b; }
  return inner(1) + inner(2);
}
int lit(void) {
  struct pt *p = &(static struct pt){3, 4};
  return p->x + p->y;
}
int main(void) {
  return counter() + shadows() + outer(1) + lit() + origin->x + nums[1] + (int)__real__ z + u.i;
}
