/* The passes' measure (doc/core/SPEC.md §34.11): four loops, each the case one pass is for, by the first argument's letter; built
   as pass-sample.c is (CI_NO_MUSL=1 bin/ci nodes). Not judged by any step: its .nodes and .core are made when it is measured. */
struct state { int x, y; double sum; unsigned char c; };
static int g[1024];
static int read_at(int *p, int i) { return p[i & 1023]; }
static void order(int *a, int *b) { if (*a > *b) { int t = *a; *a = *b; *b = t; } }
static void init(void) { for (int i = 0; i < 1024; i++) g[i] = i * 7919 % 1000; }

/* p: a struct's fields in frame memory */
static int fields(int n) { struct state s; s.x = 1; s.y = 2; s.sum = 0; s.c = 3; for (int i = 0; i < n; i++) { s.x += s.y; s.y ^= s.x >> 3; s.c += s.x; s.sum += s.c; } return s.x + (int)s.sum; }
/* e: an address and a product computed again and again */
static int shared(int n, int k) { int s = 0; for (int i = 0; i < n; i++) { int j = i & 1023; if (g[j ^ 5] * k > 500) s += g[j ^ 5] * k; else s -= g[j ^ 5] * k + 1; g[j ^ 5] = (g[j ^ 5] + 3) & 1023; } return s; }
/* o: a leaf over two objects of its caller */
static int ordered(int n) { int s = 0; for (int i = 0; i < n; i++) { int a = i & 255, b = 200 - (i & 127); order(&a, &b); s += b * 2 - a; } return s; }
/* l: a leaf that loads */
static int leaf(int n) { int s = 0; for (int i = 0; i < n; i++) s += read_at(g, i * 3) ^ i; return s; }

int main(int argc, char **argv) {
  int n = 2000000, r = 0;
  init();
  switch (argc > 1 ? argv[1][0] : 0) { case 'p': r = fields(n); break; case 'e': r = shared(n, argc); break; case 'o': r = ordered(n); break; case 'l': r = leaf(n); break; }
  return (r ^ (r >> 8) ^ (r >> 16)) & 63;
}
