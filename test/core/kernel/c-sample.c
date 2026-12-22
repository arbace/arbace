/* The flat dialect's sample (doc/core/SPEC.md §10): a C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into
   c-sample.nodes, which bin/core-kernel c-sample raises into c-sample.core and lowers back byte for byte. */
#include <stdarg.h>
struct pt { int x; unsigned flag : 3; double w; };
static const char greeting[] = "core";
static int counter = 7;
static long double half = 0.5L;

static int sum(int n, ...) {
  va_list ap; va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, int);
  va_end(ap);
  return s;
}

static int twice(int v) { return v * 2; }

static struct pt make(int x) { struct pt p = { x, 5, x / 4.0 }; return p; }

int main(void) {
  int (*f)(int) = twice;
  struct pt p = make(f(3));
  __int128 big = (__int128)p.x << 70;
  long double q = half * p.w;
  int n = 3, vla[n];
  for (int i = 0; i < n; i++) vla[i] = i && p.flag ? i : -i;
  switch (vla[2]) { case 2: counter += 1; /* fall through */ case 3 ... 5: counter += 2; break; default: goto out; }
  counter += ({ int t = sum(3, 1, 2, 3); t > 5 ? t : 0; });
out:
  return (int)(big >> 70) + (int)q + counter + (greeting[1] == 'o') - (p.flag ?: 1);
}
