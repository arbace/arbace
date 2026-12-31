/* Our own writing: an ordinary program for `bin/core-kernel native-build` (doc/core/KERNEL-NATIVE-SURVEY.md §17): its input read by scanf, its arguments, numbers read and written in floating
 * point, memory from the heap, a sort by a function's address, a jump back out of two calls, an environment of its own, output that waits for the exit. */
#include <errno.h>
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct part { double weight; int number; char name[12]; };
static jmp_buf out;
static int depth;

static int lighter(const void *a, const void *b) { const struct part *x = a, *y = b; return (x->weight > y->weight) - (x->weight < y->weight); }
static struct part make(int n, const char *name) { struct part p = { sqrt(n * 7 % 5 + 0.25), n, "" }; snprintf(p.name, sizeof p.name, "%s-%03d", name, n); return p; }
static double mean(int n, ...) { va_list l; double s = 0; va_start(l, n); for (int i = 0; i < n; i++) s += va_arg(l, double); va_end(l); return s / n; }
static void dig(int n) { if (++depth == n) longjmp(out, n); dig(n); }
static void last(void) { puts("the last word"); }

int main(int argc, char **argv) {
  long n; double a; char word[16] = "", *end;
  int got = scanf("%ld %lf %15s", &n, &a, word);
  printf("%d read: %ld %.3f %s, %g\n", got, n, a, word, strtod(word, &end));
  for (int i = 1; i < argc; i++) printf("%s%c", argv[i], i + 1 < argc ? ' ' : '\n');
  struct part *ps = calloc(6, sizeof *ps);
  for (int i = 0; i < 6; i++) ps[i] = make(i, "part");
  qsort(ps, 6, sizeof *ps, lighter);
  for (int i = 0; i < 6; i++) printf("%s %.4f%s", ps[i].name, ps[i].weight, i < 5 ? ", " : "\n");
  ps = realloc(ps, 4000 * sizeof *ps); memset(ps + 6, 0, 3994 * sizeof *ps); printf("%d of %.2Lf\n", ps[3999].number + ps[5].number, (long double)mean(3, 1.5, 2.5, 5.0));
  free(ps);
  int back = setjmp(out); if (!back) dig(5);
  printf("back from %d\n", back);
  setenv("ORDINARY", "yes", 1); printf("%s %s\n", getenv("ORDINARY"), strerror(ENOENT));
  atexit(last);
  return 7;
}
