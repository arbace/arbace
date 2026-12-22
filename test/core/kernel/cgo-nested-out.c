/* A goto out of a nested function (GNU's nonlocal goto, doc/core/SPEC.md §14.15, CR4b-Q36) and a varargs nested function. The judge
   is gcc 15.2 -O0's output, cgo-nested-out.gcc. The raiser's faults exit-label, exit-mark and nested-first break it. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* two labels, left for directly, through a function and through libc's qsort; the parent's variables kept */
static void through(void (*f)(int), int x) { f(x); puts("not reached"); }
static int leaves(int how) {
  __label__ small, large;
  int seen = 0, v[4] = {4, 2, 3, 1};
  void go(int x) { seen += x; if (x < 10) goto small; goto large; }
  int cmp(const void *a, const void *b) { seen++; if (seen == 3) go(how); return *(const int *)a - *(const int *)b; }
  if (how & 1) through(go, how);
  if (how & 2) qsort(v, 4, sizeof *v, cmp);
  go(how);
  return -1;
small:
  return seen * 10 + 1;
large:
  seen++;
  return seen * 10 + 2;
}

/* back into a loop, again and again; a return of a struct */
struct two { int x; double y; };
static struct two loop(int n) {
  __label__ next, done;
  struct two r = {0, 0.5};
  int i = 0;
  void skip(int k) { if (k == 5) goto done; if (k % 2) goto next; }
  for (; i < n; i++) {
    skip(i);
    r.x += i;
    if (i > 100) return r;
  next:;
    r.y += i;
  }
  r.x += 1000;
  return r;
done:
  r.y *= 2;
  return r;
}

/* the activation left for is the one the function was defined in */
static int which(int d, void (*up)(void)) {
  __label__ out;
  int mine = d * 3 + 1;
  void leave(void) { mine++; goto out; }
  if (d == 0) up();
  which(d - 1, d == 2 ? leave : up);
  return -mine;
out:
  return mine * 10 + d;
}

/* two levels out, past a label of the middle one's own */
static int levels(int n) {
  __label__ out;
  int s = 0;
  int middle(int k) {
    __label__ here;
    void inner(int j) { s += j; if (j > 2) goto out; if (j) goto here; }
    inner(k);
    return 1;
  here:
    s += 100;
    return 2;
  }
  for (int i = 0; i < n; i++) s += 10 * middle(i);
  return s;
out:
  return -s;
}

/* a VLA of the parent alive across the jump, calls after it */
static int sum(const int *p, int n) { int t[8], s = 0; memset(t, 9, sizeof t); for (int i = 0; i < n; i++) s += p[i]; return s + (t[3] & 1); }
static int kept(int n) {
  __label__ again;
  int turn = 0;
  int v[n];
  int *p = v;
  void out(void) { goto again; }
  for (int i = 0; i < n; i++) p[i] = i + 1;
again:
  turn++;
  int s = sum(p, n);
  if (turn < 4) { p[turn] += 10; out(); }
  return s * 10 + turn;
}

/* varargs: called directly, by its address, by itself; its parent's variables */
static int total(int (*f)(int, ...)) { return f(3, 1, 2L, 4.5); }
static int various(int base) {
  int calls = 0;
  int add(int n, ...) {
    va_list ap;
    int s = base;
    calls++;
    va_start(ap, n);
    s += va_arg(ap, int);
    s += (int)va_arg(ap, long);
    if (n > 2) s += (int)(va_arg(ap, double) * 2);
    va_end(ap);
    return n == 4 ? s + add(2, 7, 8L) : s;
  }
  int r = add(2, 10, 20L);
  r = r * 100 + total(add);
  r = r * 100 + add(4, 1, 1L, 0.5);
  return r * 10 + calls;
}

/* a goto * of its own beside a nested function */
static int threaded(const char *p) {
  void *tab[] = {&&inc, &&dbl, &&end};
  int x = 1;
  void bump(int k) { x += k; }
  goto *tab[*p++ - 'a'];
inc: bump(1); goto *tab[*p++ - 'a'];
dbl: x *= 2; goto *tab[*p++ - 'a'];
end: return x;
}

/* a definition jumped past: the function is in scope at the label all the same, called by its name and by its address */
typedef int (*fun)(int);
static int call(fun f, int x) { return f(x); }
static int past(int n) {
  int s = n;
  if (n > 2) goto l;
  s += 10;
  int g(int x) { return s * x; }
  s += call(g, 2) + g(1);
l:
  return s + call(g, 3) * 100 + g(3);
}
static int cases(int n) {
  int s = n;
  switch (n) {
  case 0: s = 5; int g(int x) { return x + s; } s += call(g, 1); break;
  case 1: s += call(g, 100); break;
  default: s += g(1000);
  }
  return s;
}
static int left(int n) {
  __label__ out;
  int s = 0;
  void j(int k) { s += k; goto out; }
  if (n) j(n);
  int g(int x) { return x * 2 + s; }
  s += g(1);
out:
  return s * 100 + call(g, 7) + g(1);
}
static int around(int n) { /* one that calls itself, in a loop's block a goto enters again; its own nested one jumped past */
  int s = 0, i = 0;
again:
  if (i & 1) goto in;
  {
    int down(int k) {
      if (k > 3) goto small;
      int half(int m) { return m / 2 + n; }
      k += half(4);
    small:
      return k <= 0 ? half(k) : down(k - 4) + 1;
    }
    s += 1;
  in:
    s = s * 7 + down(i) + call(down, 9);
  }
  if (++i < 4) goto again;
  return s;
}

int main(void) {
  printf("leaves");
  for (int i = 0; i < 16; i += 5) printf(" %d", leaves(i));
  printf(" %d %d\n", leaves(2), leaves(14));
  struct two a = loop(5), b = loop(50);
  printf("loop %d %g %d %g\n", a.x, a.y, b.x, b.y);
  printf("which %d\n", which(4, 0));
  printf("levels %d %d\n", levels(2), levels(9));
  printf("kept %d %d\n", kept(5), kept(7));
  printf("various %d\n", various(5));
  printf("threaded %d\n", threaded("ababbac"));
  printf("past %d %d\n", past(1), past(5));
  printf("cases %d %d %d\n", cases(0), cases(1), cases(2));
  printf("left %d %d\n", left(0), left(3));
  printf("around %d\n", around(1));
  long n = 0;
  for (int i = 0; i < 20000; i++) n += leaves(1) + which(2, 0);
  printf("often %ld\n", n);
  return 0;
}
