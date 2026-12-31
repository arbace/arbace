/* Our own writing: a whole program over musl, of what a C library has most work with: floats written and read, memory, sorting, strings, files, a jump out of nested calls, a child. */
#include <errno.h>
#include <float.h>
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

struct entry { char *name; double value; long double exact; int turns; };
static int by_value(const void *a, const void *b) { double x = ((const struct entry *) a)->value, y = ((const struct entry *) b)->value; return (x > y) - (x < y); }
static int by_name(const void *a, const void *b) { return strcmp(((const struct entry *) a)->name, ((const struct entry *) b)->name); }
static jmp_buf out;
static double root(double a, double x, int left) { double y = (x + a / x) / 2; if (fabs(y - x) < 1e-15 * y) return y; if (!left) longjmp(out, 7); return root(a, y, left - 1); }
static void say(FILE *to, const char *f, ...) { va_list l; va_start(l, f); fputs("| ", to); vfprintf(to, f, l); fputc('\n', to); va_end(l); }
static double mean(int n, ...) { va_list l; va_start(l, n); double s = 0; for (int i = 0; i < n; i++) s += va_arg(l, double); va_end(l); return s / n; }

int main(int argc, char **argv) {
  static const char *const texts[] = { "3.25", "-0x1.8p+3", "1e-310", "2.2250738585072014e-308", "0.1", "1e400", "-inf", "nan", "123456789012345678901234567890", "12abc" };
  static const double d[] = { 0.0, -0.0, 1.0 / 3, 2.5, 3.5, 1e21, 1e-5, 123456.789, DBL_MAX, DBL_MIN, 5e-324, -1e100 };
  struct entry *all = 0; size_t n = 0, room = 0;
  for (size_t i = 0; i < sizeof d / sizeof *d; i++) printf("%g %.3f %e %a %10.2f|%-12.4g|%+.0f %.17g\n", d[i], fabs(d[i]) < 1e22 ? d[i] : 1.5, d[i], d[i], d[i] > 1e30 ? 0.5 : d[i], d[i], fabs(d[i]) < 1e22 ? d[i] : -2.5, d[i]);
  for (size_t i = 0; i < sizeof texts / sizeof *texts; i++) {
    char *end; errno = 0; double v = strtod(texts[i], &end); int e = errno; long double w = strtold(texts[i], 0);
    if (n == room) { room = room ? 2 * room : 1; all = realloc(all, room * sizeof *all); if (!all) return 3; }
    all[n].name = strdup(texts[i]); all[n].value = isnan(v) ? 0 : v; all[n].exact = w; all[n++].turns = (int) strlen(end);
    say(stdout, "%s: %.17g %.33Lg %d %s", texts[i], v, w, (int) strlen(end), e ? strerror(e) : "fine");
  }
  qsort(all, n, sizeof *all, by_value); for (size_t i = 0; i < n; i++) printf("%s%s", all[i].name, i + 1 < n ? " < " : "\n");
  qsort(all, n, sizeof *all, by_name); for (size_t i = 0; i < n; i++) { printf("%-31s %Lg %d\n", all[i].name, all[i].exact, all[i].turns); free(all[i].name); }
  free(all);
  for (int i = 1; i <= 3; i++) { volatile int tried = i; int r = setjmp(out); if (r) printf("%d: no root, %d\n", tried, r); else printf("%d: %.15g\n", i, root(i * 7, i == 2 ? 1e9 : 1, 9 + 60 * (i == 3))); }
  printf("%.12g %.12g %.12g %.12g %.12g\n", sin(1), exp(-2.5), log(10), pow(2, 0.5), atan2(-1, 2)); printf("%.12g %.12g %.0f %.0f %ld\n", sqrt(2), mean(9, 1., 2., 3., 4., 5., 6., 7., 8., 10.), floor(-2.5), rint(2.5), lround(-2.5));
  char name[] = "figures.tmp"; FILE *f = fopen(name, "w+"); if (!f) return 4;
  for (int i = 0; i < 2000; i++) fprintf(f, "%d %.6f %s\n", i, i / 7.0, i % 3 ? "odd" : "even"); rewind(f);
  int k; double v, s = 0; char w[8]; long c = 0; while (fscanf(f, "%d %lf %7s", &k, &v, w) == 3) { s += v * (k % 5); c += w[0]; } printf("%.6f %ld %ld\n", s, c, ftell(f)); fclose(f); unlink(name);
  fflush(stdout); pid_t p = fork(); if (!p) { dprintf(1, "the child, %d words\n", argc); _exit(argc + 40); } int st; waitpid(p, &st, 0); printf("it left with %d\n", WEXITSTATUS(st));
  if (argc > 1) { long turns = atol(argv[1]); char b[64]; double t = 0; for (long i = 0; i < turns; i++) { snprintf(b, sizeof b, "%.15g", sin(i) * i); t += strtod(b, 0); } printf("%.9g\n", t); }
  return ferror(stdout) ? 1 : 0;
}
