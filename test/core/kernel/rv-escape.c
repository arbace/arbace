long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[40];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
/* a function that stays (a label): an address passed to it escapes */
static void far_store(int *p, int i, int v) { if (i > 100) goto out; p[i] = v; out:; }
/* bytes an earlier call leaves on the stack */
static void dirt(int n) { int a[16]; for (int i = 0; i < 16; i++) a[i] = 0x5a5a + n; far_store(a, 3, a[2] + 1); }
/* Item 1, P1: the kinds of escape, each a line. The real pass keeps them all equal; promote-escape (P1 removed) breaks those
   where memory is reached through the escaped address. */
static int *gp;
static int e_store(int n) { struct { int a, b; } q; q.a = n; q.b = 1; gp = &q.a; *gp += 5; return q.a * 100 + q.b; }
static int e_branch(int n) { struct { int a, b; } q; q.a = n; q.b = 4; if (n > 2) far_store(&q.a, 0, 77); return q.a * 100 + q.b; }
static int e_index(int n) { int a[4]; a[0] = 1; a[1] = 2; a[2] = 3; a[3] = 4; a[n & 3] = 50; return a[0] * 1000 + a[1] * 100 + a[2] * 10 + a[3]; }
static int e_copy(int n) { struct { int a, b; } q, r; q.a = n; q.b = 5; r = q; return r.a * 100 + r.b; }
static int e_compare(int n) { struct { int a, b; } q; q.a = n; q.b = 2; int *p = &q.b; return (p == &q.a + 1) * 10000 + q.a * 100 + q.b; }
static int e_neigh(int n) { struct { int a, b; } q; q.a = n; q.b = 3; int *p = &q.a; p[1] = 9 + n; return q.a * 100 + q.b; }
static long e_ret_helper(int n, int **out) { int a[2]; a[0] = n; a[1] = n + 1; *out = &a[1]; return a[0] + a[1]; }
static int e_union(int n) { union { int i; unsigned u; } w; w.i = -n; union { unsigned u; unsigned char b[4]; } p; p.u = 0x01020304u + n; p.b[0] = 9; return (int)(w.u >> 28) * 1000 + p.u % 1000; }
int main(int argc, char **argv) {
  int *o;
  say("store", e_store(argc + 1)); say("branch", e_branch(argc + 2)); say("index", e_index(argc + 1));
  dirt(argc); say("copy", e_copy(argc + 3)); say("compare", e_compare(argc)); say("neigh", e_neigh(argc));
  say("retaddr", e_ret_helper(argc, &o)); say("union", e_union(argc));
  return 0;
}
