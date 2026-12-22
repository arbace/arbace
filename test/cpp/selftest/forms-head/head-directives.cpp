// std: gnu++20
// queue 872: directives and comments in declarations' heads
int x = 0;
static
#if 1
const
#else
volatile
#endif
int a = 0;
#define E explicit
auto
// auto *
& f() { return x; }
struct S {
  int n;
  /* explicit */ S(int) : n(0) {}
  // explicit
  S(char) : n(0) {}
#undef E
  S(long) : n(0) {}
  /* virtual */ int v() { return 0; }
  // static register
  int w = 0;
  int /* register */ z = 0;
  /* friend */ int y = 0;
};
/* explicit(false) */ int q = 0;
int h(S s) { return s.n; }
int main() { f() = 0; /* register */ int r = 0; return a + x + h(0) + h('a') + h(0L) + r; }
