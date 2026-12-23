/* A float moved and not computed keeps its 32 bits, a signaling NaN's too, as gcc's movss, ldr s and str s do (SPEC.md §48.5: arm64's
   executable made one quiet where it was an argument in memory, loaded or stored): each callee prints the bits it sees. A C program built
   without musl (CI_NO_MUSL=1 bin/ci nodes) into floatmoves.nodes; status 0 and floatmoves.out are gcc's. A conversion (a float to a double, a
   further argument, a cast) is the machine's own and is not here (CR12-P65). */
long __syscall3(long, long, long, long);
struct pair { float a, b; };
static const unsigned bits[] = { 0x7f800001u, 0xffa00000u, 0x7fbfffffu, 0x7fc00000u, 0xffc12345u, 0x3f800001u };
static float cell[2];
static void say(const char *tag, const void *p) {
  char b[32]; int k = 0; unsigned v = *(const unsigned *)p;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 28; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
__attribute__((noinline)) static void inmem(float f) { say("argument", &f); }
__attribute__((noinline)) static void ninth(float a, float b, float c, float d, float e, float f, float g, float h, float i) { say("ninth", &i); }
__attribute__((noinline)) static float id(float f) { return f; }
__attribute__((noinline)) static float load(const float *p) { return *p; }
__attribute__((noinline)) static void store(float *p, float f) { *p = f; }
__attribute__((noinline)) static float pick(int c, float f, float g) { return c ? f : g; }
__attribute__((noinline)) static float turn(int n, float f, float g) { while (n-- > 0) { float t = f; f = g; g = t; cell[1] = g; } return f; }
__attribute__((noinline)) static void both(struct pair p) { say("member", &p.b); }
int main(void) {
  void (*through)(float) = inmem; float t;
  for (int i = 0; i < 6; i++) {
    const float *f = (const float *)&bits[i]; struct pair p;
    inmem(*f); through(*f); ninth(1, 2, 3, 4, 5, 6, 7, 8, *f);
    store(cell, *f); say("store", cell);
    t = id(*f); say("result", &t);
    t = load(f); say("load", &t);
    t = pick(i & 1, *f, *f); say("pick", &t);
    t = turn(3, 1.0f, *f); say("turn", &t);
    p.a = 0; p.b = *f; both(p);
    cell[0] = cell[1] = *f; say("assigned", cell);
  }
  return 0;
}
