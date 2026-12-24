/* C's scopes where Rust's text joins two of them (c2r-silent-1224). A for's step and a do-while's test stand after the body in
   Rust's one block: a name the body declares hid the loop's own there, so `for (int i ..; i++) { int i = 5; i++; }` stepped the
   inner i, and an object with a cleanup had it run after the step. A goto's region has its declarations hoisted before it: one
   that hides an outer name was read in its place. The run must equal ci's and gcc 15.2's; the raiser's faults loop-scope and
   hoist-name make each wrong again. */
#include <stdio.h>
static int by_for(int n) { int r = 0; for (int i = 0; i < n; i++) { int i = 5; i++; r += i; if (r > 100) break; } return r; }
static int by_do(int n) { int r = 0, x = n; do { int x = 1; x++; r += x; if (r > 100) return -1; } while (--x); return r; }
static int by_while(int n) { int r = 0, x = n; while (r++, x--) { int x = 7; x++; r += x; if (r > 100) return -1; } return r; }
static int by_continue(int n) { int r = 0; for (int i = 0; i < n; i++) { if (i == 1) continue; int i = 5; i++; r += i; if (r > 100) return -1; } return r; }
static int nested(int n) { int s = 0; for (int i = 0; i < n; i++) for (int i = 0; i < 2; i++) { int i = 3; s += i; i++; if (s > 100) return -1; } return s; }
static int forward(int x) { int a = 1, r = 0; { if (x) goto out; r += a; int a = 3; a++; r += 10 * a; out: r += 100; } return r * 10 + a; }
static int unset(int x) { int a = 1, r = 0; { if (x) goto out; r += a; int a; a = 3; r += 10 * a; out: r += 100; } return r * 10 + a; }
static int back(int n) { int a = 1, r = 0; again: { int a; a = 5; r += a + n; } a++; if (a < 4) goto again; return r * 10 + a; }
static int inner(int n) { int a = 1, r = 0; { again: r += a; int a = 7; a++; r += a; if (r < 40) goto again; } return r * 10 + a + n; }
static void bye(int *p) { printf("b%d ", *p); }
static int step(int i) { printf("s%d ", i); return i; }
static void clean_for(int n) { for (int i = 0; i < n; step(i++)) { __attribute__((cleanup(bye))) int a = i; if (i == 1) continue; if (i == 2) break; printf("m "); } }
static void clean_do(int n) { do { __attribute__((cleanup(bye))) int a = n; if (n == 2) continue; printf("m "); } while (step(--n)); }
int main(void) {
  printf("%d %d %d %d %d\n", by_for(3), by_do(3), by_while(3), by_continue(3), nested(2));
  printf("%d %d %d %d %d %d\n", forward(0), forward(1), unset(0), unset(1), back(1), inner(2));
  clean_for(4);
  clean_do(3);
  printf("\n");
  return 0;
}
