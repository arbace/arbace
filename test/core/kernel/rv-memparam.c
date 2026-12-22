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
/* Item 4, P5: a parameter in memory, written before it is read. With P5 removed (promote-memparam) its places become slots
   and the frame 0 (PS8): the call's entry still copies the argument to the frame's base + its offset, over the caller's. */
struct B { long a, b, c; };
static long pm(struct B s) { s.a = 3; s.b = 4; s.c = 5; return s.a * 100 + s.b * 10 + s.c; }
int main(int argc, char **argv) {
  long v[4];
  v[0] = 10; v[1] = 20; v[2] = 30; v[3] = 40;
  struct B x; x.a = argc + 100; x.b = argc + 200; x.c = argc + 300;
  long i = argc & 3;
  say("pm", pm(x));
  say("v", v[0] * 1000000 + v[1] * 10000 + v[2] * 100 + v[3] + v[i] * 0);
  say("x", x.a * 1000000 + x.b * 1000 + x.c);
  return 0;
}
