/* ci-run verdict: exit 0. Functions gcc -O0 emits only when something it keeps reaches them, and nothing does: a static inline
   function, an always_inline one, one only such a function calls, and a nested function with what only it calls. Each calls a
   function nothing defines, and the program links (queue 869, doc/core/SPEC.md §13.12). The reached ones of each kind run. */
#include <stdlib.h>
void nowhere(void);

static inline void leaf(void) { nowhere(); }
static inline void dead(void) { leaf(); }
static __attribute__((always_inline)) void dead_always(void) { nowhere(); }
static inline void of_nested(void) { nowhere(); }

static inline int one(void) { return 1; }
static __attribute__((always_inline)) int two(void) { return 2; }
static int plain_dead(void) { return one(); }

int main(void) {
  int k = 4;
  void n_dead(void) { of_nested(); nowhere(); }
  void n_dead_caller(void) { n_dead(); }
  int n_inner(void) { return k; }
  int n_live(void) { return n_inner() + two(); }
  if (one() != 1) abort();
  if (n_live() != 6) abort();
  return 0;
}
