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
/* Item 2, P4: a function that calls setjmp. Its body is dc.prompt's region, which flow does not walk: with P4 removed
   (promote-setjmp) P3 sees no load, and a place read before it is written becomes a slot (0) where memory had the bytes
   dirt left. The real pass leaves the function. */
int setjmp(long *);
void longjmp(long *, int);
static long jb[8];
static void jump(int v) { longjmp(jb, v); }
static int sj(int n) {
  struct { int a, b, c, d; } q;
  if (n > 1000) { q.a = 1; q.b = 2; q.c = 3; q.d = 4; }
  int r = 0;
  int k = setjmp(jb);
  if (k == 0) { r = q.a + q.b + q.c + q.d; q.a = 7; jump(n + 1); }
  return r * 1000 + k * 100 + q.a;
}
int main(int argc, char **argv) {
  dirt(argc);
  say("sj", sj(argc));
  return 0;
}
