/* K3's c2r, __func__ (queue 816, K3-D7 (a), doc/core/K3-BRIEF.md §5's K3-S2; C11 6.4.2.2): each function's own name as a
   static array of char, `static const char __func__[] = "name";` as if declared at the opening brace; gcc's __FUNCTION__
   is the same name. The kernel's pr_* and WARN sites pass it as a string (%s), take its size, index it, compare it and keep
   it in a structure; a nested block, a loop and a statement expression still see the enclosing function's name, a static
   function's too, and two functions' names are two objects. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>

struct site { const char *fn; int line; };

static void report(const char *fn, int line) { printf("%s:%d\n", fn, line); }

static struct site here(void) {
  struct site s = { __func__, __LINE__ };
  return s;
}

static const char *name_of_helper(void) { return __func__; }

int counted(int n) {
  int total = 0;
  for (int i = 0; i < n; i++) {
    { total += (int) sizeof __func__; }
  }
  report(__func__, n);
  return total + ({ int k = (int) strlen(__func__); k; });
}

static int letters(void) {
  int sum = 0;
  for (unsigned i = 0; i < sizeof(__func__) - 1; i++) sum += __func__[i];
  printf("%s has %zu bytes, last %d, sum %d\n", __func__, sizeof __func__, __func__[sizeof __func__ - 1], sum);
  return sum;
}

int main(void) {
  struct site s = here();
  printf("%s %d\n", s.fn, s.line > 0);
  printf("%s\n", name_of_helper());
  printf("counted %d\n", counted(3));
  letters();
  printf("%s %s\n", __func__, __FUNCTION__);
  printf("same %d, distinct %d\n", strcmp(__func__, "main") == 0, name_of_helper() != __func__);
  const char *p = __func__;
  printf("%c%c %d\n", p[0], p[3], (int) sizeof(__func__));
  return 0;
}
