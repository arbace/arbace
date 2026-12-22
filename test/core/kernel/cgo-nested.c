/* GNU's nested functions (doc/core/SPEC.md §14.14, CR4b-Q32), a program of bin/core-kernel cgo-sample: each run must equal ci's.
   A nested function is a Go closure over its parent's variables; its address ci's, through the closure last put in its package
   variable. The raiser's faults nested-stale and array-read break it (cgo-controls). */
#include <stdio.h>
#include <stdlib.h>

struct pt { int x, y; double w; };

/* a parent's scalar, array and struct read and written; a call beside a read of what it changes */
static int counts(int n) {
  int a = 1, tab[4] = {1, 2, 3, 4};
  struct pt p = {1, 2, 0.5};
  int bump(int by) {
    a += by;
    tab[by & 3] *= 2;
    p.x++;
    p.w *= by;
    return n++;
  }
  int r = a + bump(2);
  r = r * 10 + tab[1] + bump(1) + tab[1];
  r = r * 10 + (p.x + bump(3)) * p.x;
  return r * 100 + n + (int)(p.w * 10) + tab[3] + a;
}

/* recursion, a static, a local of the parent's name, a nested one within, a struct passed and returned */
static struct pt walk(int depth) {
  struct pt total = {0};
  struct pt add(struct pt q, int k) {
    static int calls;
    int depth = ++calls;
    void twice(void) { total.y += 2 * depth; q.x += total.y; }
    if (k > 0) {
      twice();
      q.x += k;
      return add(q, k - 1);
    }
    total.x += q.x;
    q.y = depth;
    return q;
  }
  struct pt z = add((struct pt){.w = 1.5}, depth);
  z.w += total.x;
  return z;
}

/* its address given to libc and to a function; a frame of its own; the parent's object whose address leaves it */
static int apply(int (*f)(int), int x) { return f(x) + f(x + 1); }
static int sorted(int *v, int n, int down) {
  int compares = 0, last = 0;
  int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    compares = 1;
    return down ? (x < y) - (x > y) : (x > y) - (x < y);
  }
  int note(int x) {
    int own[2] = {x, compares};
    int *q = own;
    last += q[1] + *q;
    return snprintf(0, 0, "%d", last);
  }
  int *addr = &last;
  qsort(v, n, sizeof *v, cmp);
  *addr += 3;
  int (*f)(int) = down ? note : &note;
  return apply(f, v[0]) * 1000 + last;
}

/* each activation's closure its own */
static int activation(int d, int (*up)(int)) {
  int mine = d * 10;
  int get(int x) { return mine + x + (up ? up(x) : 0); }
  if (d == 3) return get(1) + apply(get, 5);
  return activation(d + 1, 0) + apply(get, d);
}

/* auto declarations: one that calls the other */
static int mutual(int n) {
  auto int odd(int);
  int even(int k) { return k == 0 ? n : odd(k - 1); }
  int odd(int k) { return k == 0 ? -n : even(k - 1); }
  int unused(int k) { return k; }
  return even(n) * 100 + odd(n + 2);
}

/* a goto of its own beside the parent's; a VLA; a loop's variable */
static int jumps(int n) {
  int s = 0, v[n];
  for (int i = 0; i < n; i++) {
    void put(int x) { if (x < 0) goto out; v[i] = x + i; out: s++; }
    put(i & 1 ? -1 : i * 2);
    if (i & 1) v[i] = 7;
    if (s > 50) goto out;
  }
out:
  for (int i = 0; i < n; i++) s = s * 3 + v[i];
  return s;
}

/* a static array read beside a call that changes it (no nested function: the same rule) */
static int table[3] = {5, 6, 7};
static int grow(void) { table[1] += 10; return 1; }
static int beside(void) { return table[1] * 100 + grow(); }

/* only the nested function calls through ci (the thread is its parent's too); a VLA's size a file's object */
static int width = 3;
static void says(int n) {
  int row[width];
  void say(int k) { row[k % width] = n; printf("says %d\n", k * n + row[k % width]); }
  say(2);
  say(5);
}

int main(void) {
  int v[5] = {3, -4, 9, 0, 5};
  printf("counts %d\n", counts(3));
  for (int i = 0; i < 4; i++) { struct pt p = walk(i); printf("walk %d %d %g\n", p.x, p.y, p.w); }
  printf("sorted %d", sorted(v, 5, 1)); printf(" %d %d\n", v[0], sorted(v, 5, 0));
  for (int i = 0; i < 5; i++) printf(" %d", v[i]);
  printf("\nactivation %d\n", activation(1, 0));
  printf("mutual %d %d\n", mutual(4), mutual(7));
  printf("jumps %d %d\n", jumps(5), jumps(1));
  says(7);
  printf("beside %d %d\n", beside(), beside());
  return 0;
}
