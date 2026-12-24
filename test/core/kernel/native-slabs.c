/* Many small mappings, and the windows native code reaches them by (doc/core/BACKEND-PILOT.md §25.9; native-windows-1223). A native
   access outside its windows is a step, done by the evaluator, so what is asserted beside the output is how many there are.
   argv[1]:

   m  musl's malloc in small: 48 mappings of 1 to 5 pages, every third one given back and mapped again (the holes filled), each 200 times read and
      written in turn. Side by side they are one slab, a step or two; each by itself, a step for almost every access (the control,
      CI_MMAP_APART=1).
   c  structures copied and zeroed among four slabs (private and shared mappings in turn, which are never joined), 200 times: with the
      allocator the two spare windows are asked by a copy too (the control: the same image without the allocator, which has no
      code for them).
   e  500 signals, each handler's a new entry from Go, which reads and writes three slabs: the windows of the entry before are the
      next one's (the control, --native-windows fresh).

   A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-slabs.nodes, raised into native-slabs.core
   (arbace.kernel.cstruct/flat-text, unit name native-slabs); its output goes through write(2). */
long __syscall1(long, long);
long __syscall2(long, long, long);
long __syscall3(long, long, long, long);
long __syscall4(long, long, long, long, long);
long __syscall6(long, long, long, long, long, long, long);
enum { PAGE = 4096, N = 48, TURNS = 200 };
struct big { long v[12]; };
struct sa { void (*h)(int); unsigned long flags; void (*r)(void); unsigned long mask; };

static char *map(long n, int shared) { return (char *)__syscall6(9, 0, n, 3, (shared ? 1 : 2) | 0x20, -1, 0); }

static long put(char *b, long v) {
  char t[24];
  int i = 24, n = 0;
  if (v < 0) { b[n++] = '-'; v = -v; }
  do t[--i] = '0' + v % 10; while (v /= 10);
  while (i < 24) b[n++] = t[i++];
  return n;
}
static void say(const char *s, long v) {
  char b[64];
  int n = 0;
  while (*s) b[n++] = *s++;
  n += put(b + n, v);
  b[n++] = '\n';
  __syscall3(1, 1, (long)b, n);
}

static long touch(char **a, int n, int turns) {
  long s = 0;
  for (int t = 0; t < turns; t++)
    for (int i = 0; i < n; i++) {
      long *p = (long *)(a[i] + 8 * (t % 500));
      s += *p + 1;
      *p = s & 0xffff;
    }
  return s;
}

static long copies(struct big **g, int turns) {
  long s = 0;
  for (int t = 0; t < turns; t++)
    for (int i = 0; i < 4; i++) {
      struct big *d = g[(i + 1) & 3] + 1, *f = g[i];
      f->v[t % 12] += t + i;
      *d = *f;
      s += d->v[t % 12];
      *d = (struct big){0};
      s += d->v[11];
    }
  return s;
}

static char *slab[3];
static long seen;
static void on(int sig) { for (int i = 0; i < 3; i++) seen += ++*(long *)slab[i] + sig; }

int main(int argc, char **argv) {
  char *a[N];
  switch (argc > 1 ? argv[1][0] : 'm') {
  case 'm':
    for (int i = 0; i < N; i++) a[i] = map((i % 5 + 1) * PAGE, 0);
    for (int i = 0; i < N; i += 3) __syscall2(11, (long)a[i], (i % 5 + 1) * PAGE);
    for (int i = 0; i < N; i += 3) a[i] = map((i % 5 + 1) * PAGE, 0);
    say("sum ", touch(a, N, TURNS));
    return 0;
  case 'c':
    for (int i = 0; i < 4; i++) a[i] = map(PAGE, i & 1);
    say("copies ", copies((struct big **)a, TURNS));
    return 0;
  case 'e': {
    struct sa s = {on, 0, 0, 0};
    for (int i = 0; i < 3; i++) slab[i] = map(PAGE, i & 1);
    __syscall4(13, 10, (long)&s, 0, 8);
    long me = __syscall1(39, 0);
    for (int i = 0; i < 500; i++) __syscall2(62, me, 10);
    say("seen ", seen);
    return 0;
  }
  }
  return 2;
}
