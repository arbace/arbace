/* c-volatile-1222 (doc/core/SPEC.md §12.10, §34): the passes beside C's volatile accesses. A kept_ function's volatile loads,
   stores and copies are the same after the passes, in the same order, as before (arbace.kernel.passes check); each object has a
   type of its own, so the order shows. main's status is 42. The controls: volatile-drop (kept_unused), volatile-merge (kept_member,
   kept_element, kept_wait), volatile-move (kept_order), volatile-slot (kept_local, kept_loop, kept_wide, kept_inlined). */
struct s { int pad; volatile int flag; };
volatile int i;
volatile short h;
volatile signed char c;
volatile long l;
volatile int a[4];
struct s st;
volatile struct { int x, y; } w;
int plain;
int kept_unused(void) { i; (void) h; (i, c); return 0; }
int kept_twice(void) { return i + i; }
int kept_member(struct s *p) { return p->flag + p->flag; }
int kept_element(int k) { return a[k & 3] - a[k & 3]; }
int kept_wait(void) { int n = st.flag; while (!st.flag) n++; return n + st.flag; }
int kept_order(void) { int x = i; int y = h; int z = c; return z * 9 + y * 3 + x; }
int kept_stores(void) { l = 1; l = 1; l = 2; return 0; }
int kept_after_store(void) { a[1] = 7; return a[1]; }
int kept_local(void) { volatile int x = 1; x; x = 2; x = 3; return x + x; }
int kept_wide(void) { volatile double d = 1.5; d = d * 2; return d; }
int kept_loop(void) { volatile int x; int n = 0; for (x = 0; x < 3; x++) n++; return n; }
int kept_whole(void) { w; w.x = 1; w = w; return w.y; }
static int leaf(volatile int *p) { return *p + *p; }
int kept_inlined(void) { volatile int x = 2; return leaf(&x); }
/* plain accesses beside a volatile one stay free: the second read of st.pad is the first's */
int free_plain(struct s *p) { int x = p->pad; i; return x + p->pad; }
int main(void) {
  int s = 0;
  i = 5; h = 2; c = 1; a[1] = 3; st.flag = 1; st.pad = 4; w.y = 6;
  s += kept_unused() + kept_twice() + kept_member(&st) + kept_element(1);  /* 12 */
  s += kept_wait() + kept_order() + kept_stores() + l;                       /* 12 + 2 + 20 + 2 = 36 */
  s += kept_after_store() - 7 + kept_local() - 6 + kept_wide() - 3 + kept_loop() - 3; /* 36 */
  s += kept_whole() + kept_inlined() - 4 + free_plain(&st) - 8;              /* 42 */
  return s;
}
