/* The passes' second sample (doc/core/SPEC.md §34.9), as pass-sample.c is built and judged: frame memory made slots, values
   shared, leaves that touch memory. Each function holds the case one rule is for. With the argument n a load through a null
   pointer in a leaf: the fault's line names it. */
long __syscall3(long, long, long, long);
static int g[8];

static void say(const char *tag, unsigned long v) {
  char b[40];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}

struct s { int x; unsigned char c; short h; double d; float f; long l; };
union both { int i; unsigned u; };
union part { unsigned u; unsigned char b[4]; };

/* leaves that touch memory: inlined where the argument is the address of a caller's object */
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static int second(int *p) { return p[1]; }
/* a function that stays (a label): the caller's object escapes to it */
static void far_store(int *p, int i, int v) { if (i > 100) goto out; p[i] = v; out:; }

/* P1-P3: fields at one width each, wrapped to their types, read with the other sign */
static unsigned long fields(int n) {
  struct s v; union both w;
  v.x = n; v.c = 300 + n; v.h = 70000 + n; v.d = n * 0.5; v.f = 0.1; v.l = 1;
  for (int i = 0; i < 5; i++) { v.x += v.c; v.l = v.l * 31 + v.x; v.d += v.f; }
  w.i = -n;
  return v.l * 7 + v.h + (unsigned long)(v.d * 1e9) + w.u;
}
/* P2: a place read at another width */
static int parts(unsigned u) { union part p; p.u = u; p.b[1] = 1; return p.u + p.b[0]; }
/* P1: the address goes to a function, which writes the neighbour */
static int escapes(int n) { struct { int a, b; } q; q.a = n; q.b = 5; far_store(&q.a, 1, n * 3); return q.a * 100 + q.b; }
/* P3: read where one way does not write it (the bytes an earlier call left: any value but not changed by the passes) */
static void dirt(int n) { int a[16]; for (int i = 0; i < 16; i++) a[i] = 0x5a5a + n; far_store(a, 3, a[2] + 1); }
static int unset(int n) { struct { int a, b, c, d; } q; if (n > 1000) { q.a = 1; q.b = 2; q.c = 3; q.d = 4; } return (q.a + q.b + q.c + q.d) != 0; }
static int swapped(int n) { int a = n, b = n * 2 + 1; swap(&a, &b); int c[2]; c[0] = a; c[1] = b; return a * 1000 + second(c); }

/* E2, E3: a value of slots, of memory; the slot written, the memory written (whole, in part, by a call); one arm alone */
static int slots(int x, int y, int z) { int a = x * y + z; x++; int b = x * y + z; int c = x * y + z; return a * 10000 + b * 100 + c; }
static int stores(int *p, int i, int j) { int a = p[i + 1] * 3; p[j + 1] = a + 1; int b = p[i + 1] * 3; return a * 1000 + b + p[i + 1] * 3; }
static unsigned inside(unsigned *p) { unsigned a = p[1]; ((unsigned char *)p)[6] = 9; unsigned b = p[1]; p[2] = 77; return a * 31 + b + p[1]; }
static int calls(int i) { int a = g[i + 1] + 7; far_store(g, i + 1, a * 2); return a * 1000 + (g[i + 1] + 7); }
static int arm(int n, int x, int y) { int r = 1; if (n) r = x * y + 11; return r * 1000 + (x * y + 11); }
static int looped(int n, int x) { int s = x * 3 + n; for (int i = 0; i < 3; i++) { s += x * 3 + n; x += i; } return s + (x * 3 + n); }
static int divided(int a, int b) { int r = a / b * 2; r++; return r * 100 + a / b * 2; }

int main(int argc, char **argv) {
  if (argc > 1 && argv[1][0] == 'n') return second((int *)(long)(argc - 2));
  say("fields", fields(argc + 3)); say("parts", parts(0x12345600u + argc)); say("escapes", escapes(argc + 6));
  dirt(argc); say("unset", unset(argc)); say("swapped", swapped(argc + 4));
  say("slots", slots(argc + 2, argc + 4, 2));
  for (int i = 0; i < 8; i++) g[i] = i * 5 + argc;
  say("stores", (unsigned long)stores(g, 2, 2) * 100000 + stores(g, 2, 4));
  say("inside", inside((unsigned *)g)); say("calls", calls(argc)); say("arm", arm(argc - 1, 5, argc + 1) + arm(argc, 6, 7));
  say("looped", looped(argc, 4)); say("divided", divided(100 + argc, argc + 6));
  return 0;
}
