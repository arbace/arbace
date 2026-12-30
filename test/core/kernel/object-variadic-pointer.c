/* Pointers to variadic functions, and a callee named after statements (doc/core/SPEC.md §15.65): a member, a parameter, a local and a comparison
   of one, called with integers, a pointer and a double; the unit's own variadic function through one; a call through a statement
   expression that ends in a function's address, its statements run first. Arbace's own, EPL-1.0. */
/* c2r-text: ...) -> i32 */
/* c2r-mutant: fnp-fixed */
/* c2r-mutant: callee-stmts */

typedef int say_t(const char *f, ...);
extern int loud(const char *f, ...), quiet(const char *f, ...);
struct channel { int uses; say_t *say; };
struct channel channel = { 0, loud };
int touched;
extern int step(int by);

int own_sum(const char *f, ...) {
  __builtin_va_list ap;
  int s = 0;
  __builtin_va_start(ap, f);
  for (; *f; f++) s = s * 10 + (*f == 'd' ? __builtin_va_arg(ap, int) : (int)__builtin_va_arg(ap, long));
  __builtin_va_end(ap);
  return s;
}
int through(say_t *say, short n) { return say ? say("%d %s %.1f\n", n, "words", 1.5f) : -1; }
int by_member(int n) { channel.uses++; return channel.say("%d\n", n); }
int choose(int v) {
  say_t *s = v ? quiet : loud;
  if (s == quiet) channel.say = s;
  return s("%d %d\n", v, channel.uses);
}
int own_through(void) { say_t *volatile s = own_sum; return s("dld", 1, 2L, 3); }

/* the callee's statements before the arguments; a fixed one too */
#define CALL(f) ({ touched = touched * 2 + 1; &f; })
int named(int n) { return CALL(loud)("%d %ld\n", n, 7L); }
int named_fixed(void) { return CALL(step)(5); }
void named_only(void) { CALL(loud)("plain\n"); }
