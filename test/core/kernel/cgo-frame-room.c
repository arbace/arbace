/* A VLA whose address leaves it, and objects aligned past the C frame's 16 bytes (doc/core/SPEC.md §14.14, CR4b-Q33 and Q34),
   a program of bin/core-kernel cgo-sample: each run must equal ci's. The raiser's faults vla-room and align-up break it
   (cgo-controls). */
#include <stdio.h>
#include <string.h>

static int fill(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { p[i] = i * i; s += p[i]; } return s; }

/* given to a function, a pointer into it, its size, an index before its array */
static int leaves(int n) {
  int v[n + 1], w[n];
  int *q = &v[n];
  int s = fill(v, n) + fill(w, n);
  *q = 1000;
  w[0] += v[n] + *(v + 2);
  memmove(w + 1, w, (n - 1) * sizeof *w);
  return s + w[1] * 2 + (int)(sizeof v / sizeof *v) + (n - 1)[v] * 7 + n[q - n];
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

/* 32, 64 and 128 bytes, arrays, a struct and a scalar beside others; structs passed through ci, whose bytes take the frame's
   free room, not an object's */
struct wide { _Alignas(64) int a[3]; char c; };
static double taken(struct cell a, struct cell b) { return a.x * 3 + b.x + a.tag; }
static long aligned(int x, double (*f)(struct cell, struct cell)) {
  _Alignas(32) char buf[24] = "abcdefghijklmnopqrstuvw";
  _Alignas(32) char other[24] = "ABCDEFGHIJKLMNOPQRSTUVW";
  char near = 'x', *np = &near;
  _Alignas(128) int one = x;
  struct wide w = {{1, 2, x}, 'w'};
  struct wide *wp = &w;
  int *op = &one;
  struct cell c = {'c', x}, d = {'d', x + 1};
  long r = ((unsigned long)buf % 32) + ((unsigned long)other % 32) + ((unsigned long)op % 128) + ((unsigned long)wp % 64);
  r += (long)f(c, d) * 100;
  *op += buf[1] + *np;
  wp->a[1] += one;
  for (int i = 0; i < 24; i++) r = r * 3 + buf[i] + other[i] * 2;
  return r * 1000 + w.a[1] * 10 + w.a[2] + wp->c;
}

/* a VLA of a loop's body, freed at each of its ends (the frames below it stand where ci's do), its size a file's object;
   one a goto passes again */
static int rows;
static long below(void) { char c, *p = &c; return (long)p; }
static int inner(int n) {
  int s = 0;
  long first = below(), moved = 0;
  for (int i = 0; i < n; i++) {
    int v[rows + i];
    if (i == 1) continue;
    s += fill(v, i + 1) + sizeof v;
    for (int j = 0; j < 9; j++) { char u[n]; char *q = u; *q = j; if (j == 2) break; s += *q; }
    if (i == 5) break;
    moved |= first - below();
  }
  return s * 10 + (moved != 0) + (first != below()) * 2;
}
static int again(int n) {
  int s = 0, lower = 0;
  long first = 0;
next:;
  int v[n + 1];
  int *p = v;
  p[n] = n;
  if (!first) first = (long)p;
  lower |= (long)p < first; /* each pass's room is smaller, the pass before's given back */
  s = s * 3 + v[n];
  if (n-- > 0) goto next;
  return s * 10 + lower;
}

/* a statement expression's stays machine, by name; the static its size names stays in crt for it */
static int depth;
static int within(void) { return ({ int v[depth]; fill(v, 2) + (int)sizeof v; }); }

int main(void) {
  rows = 4;
  printf("leaves %d %d\n", leaves(3), leaves(9));
  printf("cells %g\n", cells(4, "xyz"));
  printf("aligned %ld %ld\n", aligned(5, taken), aligned(-1, taken));
  depth = 5;
  printf("inner %d %d\n", inner(4), inner(9));
  printf("again %d\n", again(5));
  printf("within %d\n", within());
  return 0;
}
