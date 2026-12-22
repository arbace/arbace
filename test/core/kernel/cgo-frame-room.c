/* A VLA whose address leaves it, and objects aligned past the C frame's 16 bytes (doc/core/SPEC.md §14.14, CR4b-Q33 and Q34),
   a program of bin/core-kernel cgo-sample: each run must equal ci's. The raiser's faults vla-room and align-up break it
   (cgo-controls). */
#include <stdio.h>
#include <string.h>

static int fill(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { p[i] = i * i; s += p[i]; } return s; }

/* given to a function, a pointer into it, its size */
static int leaves(int n) {
  int v[n + 1], w[n];
  int *q = &v[n];
  int s = fill(v, n) + fill(w, n);
  *q = 1000;
  w[0] += v[n] + *(v + 2);
  memmove(w + 1, w, (n - 1) * sizeof *w);
  return s + w[1] * 2 + (int)(sizeof v / sizeof *v);
}

/* two rooms and a frame object, one written through another's end */
struct cell { char tag; double x; };
static double cells(int n, const char *s) {
  int k = n * 2, len = strlen(s);
  char text[len + 1];
  struct cell c[k];
  struct cell *p = c;
  double last = 0, *at = &last;
  strcpy(text, s);
  for (int i = 0; i < k; i++, p++) { p->tag = text[i % 3]; p->x = i * 0.5; }
  while (p-- > c) *at += p->x * p->tag;
  return last;
}

/* 32 and 128 bytes, an array and a scalar beside others */
struct wide { _Alignas(64) int a[3]; char c; };
static long aligned(int x) {
  _Alignas(32) char buf[5] = "abc";
  char near = 'x', *np = &near;
  _Alignas(128) int one = x;
  struct wide w = {{1, 2, x}, 'w'};
  struct wide *wp = &w;
  int *op = &one;
  long r = ((unsigned long)buf % 32) + ((unsigned long)op % 128) + ((unsigned long)wp % 64);
  *op += buf[1] + *np;
  wp->a[1] += one;
  return r * 1000000 + w.a[1] * 10 + w.a[2] + wp->c;
}

int main(void) {
  printf("leaves %d %d\n", leaves(3), leaves(9));
  printf("cells %g\n", cells(4, "xyz"));
  printf("aligned %ld %ld\n", aligned(5), aligned(-1));
  return 0;
}
