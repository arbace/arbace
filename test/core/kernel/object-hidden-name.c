/* kernel-survey-2-1226, c2r-stmt-scope-1226 (doc/core/SPEC.md §62): an object of a statement expression that hides one of its name outside, which is read
   again after it, or a function's: its scope ends with the expression, wherever that stands. Before, Rust's `let` hid the outer one to its block's end, silently.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: stmt-scope */
extern void put(int);
extern int shared;
static int own;
#define TWICE(x) ({ int j_ = (x) * 2; int k = j_; put(k); })
int plain(int k) { TWICE(k); put(k); (void)TWICE(3); return k; }
int comma(int a) { int k = 1; a++, TWICE(a); put(k); a = (TWICE(5), k); return a * 10 + k; }
int arms(int a) { int k = 1; if (a) TWICE(4); a > 1 ? TWICE(6) : (void)0; a > 2 && ({ int k = 7; put(k); k; }); return k; }
int deep(void) { int k = 1; ({ TWICE(k); put(k); int k = 3; TWICE(k); put(k); }); return k; }
int loops(int n) {
  int k = n, i;
  for (TWICE(n), i = 0; i < n; TWICE(i), i++) k++;
  while (n-- > 0) { TWICE(n); k += 10; }
  switch (i) { case 2: TWICE(9); k += 100; }
  return k;
}
int kinds(void) {
  int k __attribute__((aligned(32))) = 1, v[2] = { 8, 9 };
  TWICE(10);
  ({ int v = 2; put(v); });
  { struct s { int a; } w = { 11 }; ({ struct s { long b; } w = { 12 }; put(w.b); }); put(w.a); }
  return k * 100 + v[1];
}
int jump(int n) { int k = 1; ({ int k = n; again: put(k); if (k-- > 0) goto again; }); return k; }
int statics(void) { own = 5; ({ int shared = 2, own = 3; put(shared + own); }); return shared * 10 + own; }
int again(void) { TWICE(1); int k = 5; TWICE(2); { int k = 6; TWICE(3); put(k); } return k; }
_Noreturn void halt(int);
int wrapped(int a) { int k = a; ({ int k __attribute__((aligned(64))) = 2; put(k); }); put(*&k); return k; }
int named(int a) { ({ unsigned long halt = a; put(halt); }); return (void *)halt == (void *)(unsigned long)a; }
int hoisted(int n) { int k = 1; ({ if (n) goto in; int k = 2; put(k); in: put(9); }); return k; }
