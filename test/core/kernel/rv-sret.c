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
/* F1: a call whose aggregate result goes to the caller's frame by its :sret attribute names the frame with no flat.frame:
   promote takes the frame to be unnamed, sets :frame 0, and the callee's result lands in the frame above (main's v). */
struct T { long a, b, c; };
static struct T mk(long x) { struct T t; t.a = x; t.b = x + 1; t.c = x + 2; return t; }
static long get(long x) { return mk(x).c; }                 /* a member of a call's result */
static struct T wrap(long x) { return mk(x * 10); }          /* a wrapper returning the result */
static long use(struct T t) { return t.a + t.b + t.c; }
static long pass(long x) { return use(mk(x)); }              /* the result passed on by value */
int main(int argc, char **argv) {
  long v[4];
  v[0] = 10; v[1] = 20; v[2] = 30; v[3] = 40;
  long i = argc & 3;
  say("get", get(argc));
  say("v1", v[0] * 1000000 + v[1] * 10000 + v[2] * 100 + v[3] + v[i] * 0);
  say("pass", pass(argc + 5));
  say("v2", v[0] * 1000000 + v[1] * 10000 + v[2] * 100 + v[3]);
  v[0] = 11;
  struct T w = wrap(argc);
  say("wrap", w.a * 10000 + w.b * 100 + w.c);
  say("v3", v[0] * 1000000 + v[1] * 10000 + v[2] * 100 + v[3]);
  return 0;
}
