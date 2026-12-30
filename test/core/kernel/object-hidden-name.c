/* kernel-survey-2-1226 (doc/core/SPEC.md §15.60): an object of a statement expression that hides one of its name outside, which is read
   again after it: its scope ends with the expression, wherever that stands. Before, Rust's `let` hid the outer one to its block's end, silently.
   A function hidden so has its own way, the local's other name: a jump's local stands at the head of its loop, over every call in it.
   (wrapped, named and hoisted are c2r-stmt-scope-1226's.)
   Arbace's own, EPL-1.0. */
/* c2r-mutant: stmt-scope */
/* c2r-mutant: shadow-fn */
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
int chosen(int a) { int k = 1; _Generic(a, int: TWICE(a), default: 3); return k; }
int again(void) { TWICE(1); int k = 5; TWICE(2); { int k = 6; TWICE(3); put(k); } return k; }
struct ring { struct ring *next, *prev; };
extern int ring_self(struct ring *);
extern int one(int);
static int inner(int v) { return v + 1; }
int function(int (*o)(int)) { ({ int (*one)(int) = o; put(one(2)); }); o = one; return o(3) + one(4); }
int looped(int n) { int r = inner(1); again: ({ int inner = n; put(inner); if (n-- > 2) goto again; }); return r + inner(4); }
int entered(int n) {
  int r = 0;
  if (n == 3) goto mid;
  r = inner(n);
  { int inner = 5; r += inner; mid: r++; inner = n; put(inner); }
  if (n-- > 0) goto mid;
  return r + inner(4);
}
int externs(int n) { int shared = n; ({ extern int shared; put(shared); }); { extern int shared; shared++; } return shared; }
int kept(int n) { int k = n; ({ static int k = 7; put(k++); }); for (int k = 0; k < 2; k++) put(k); return k; }
int itself(void) {
  struct ring h = { &h, &h }; int k = 20;
  put(ring_self(&h)); ({ struct ring h = { &h, &h }; put(ring_self(&h)); }); ({ int k = sizeof k; put(k); });
  put(({ __typeof__(k) k_ = (k); __typeof__(k_) k = k_ + 1; k; }));
  return ring_self(&h) + k;
}
int from_outer(int k) { ({ int *p = &k; int k = *p * 2; put(k); }); return k; }
int whole(int i) { struct pair { int a, b; } k = { 1, 2 }, r; r = (put(0), ({ struct pair k = { 3, i++ }; put(k.a); k; })); return k.a * 100 + r.b * 10 + i; }
_Noreturn void halt(int);
int wrapped(int a) { int k = a; ({ int k __attribute__((aligned(64))) = 2; put(k); }); put(*&k); return k; }
int named(int a) { ({ unsigned long halt = a; put(halt); }); return (void *)halt == (void *)(unsigned long)a; }
int hoisted(int n) { int k = 1; ({ if (n) goto in; int k = 2; put(k); in: put(9); }); return k; }
/* (kread-1226) a for's own declaration that hides a local, a parameter, another for's */
int fors(int n) {
  int i = n, s = 0;
  for (int i = 0; i < 3; i++) s += i;
  for (int n = 5, *p = &n; *p > 3; n--) { s += n; for (int n = 1; n < 3; n++) put(n); }
  put(i);
  return s * 100 + n * 10 + i;
}
