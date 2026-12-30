/* kernel-random-1226 (doc/core/SPEC.md §15.66): a statement expression whose goto passes a declaration, forward and back, from two
   blocks to one label. Arbace's own, EPL-1.0. */
/* c2r-mutant: label-value */
extern int step(int what);
struct pair { int a, b; };
struct pair last = { 8, 9 };
int over(int n) { return ({ if (n & 2) goto done; int r = step(n); step(r + 10); done: ; 3; }) + n; }
int twice(int n) { return ({ if (n > 1) goto done; int r = 4; if (n) goto done; struct pair p = last; step(r + p.b); done: ; n * 2; }); }
int around(int n) {
  int r = 7;
  n += ({ int k = 0; again: ; if (n & 4) goto done; int r = k + 1; step(r); if (++k < 3) goto again; done: ; int s = k * 5; s + 1; });
  return n + r;
}
int two(int n) { return ({ if (n & 1) goto first; step(20); first: ; if (n & 2) goto second; int r = n; step(r + 30); second: ; r = 5; r; }); }
