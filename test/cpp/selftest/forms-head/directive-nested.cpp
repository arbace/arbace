// std: gnu++20
// queue 872: directives in an enumeration, between declarations, in a switch's and a loop's block
// text: {:directive 1}
#define N 1
struct Box { int v; };
enum K {
  K1 = N,
#undef N
#define N 2
  K2 = N
};
#undef N
#define N 1
static int body (void) {
  int a = N;
#undef N
#define N 2
  struct Box b = { N };
  int c = N;
#undef N
#define N 3
  static int d = N;
  return a * 1000 + b.v * 100 + c * 10 + d;
}
#undef N
#define N 1
static int nested (int x) {
  switch (x) {
  case N: {
#undef N
#define N 5
    int y = N;
    for (int i = 0; i < 1; i++) {
#undef N
#define N 6
      int z = N;
      y = y * 10 + z;
    }
    return y;
  }
  }
  return 0;
}
static int pack (void) {
  int n = 0;
#pragma pack (push, 1)
  struct Q { char c; long l; } q = { 0 };
#pragma pack (pop)
  struct R { char c; long l; } r = { 0 };
  return n + (sizeof (q) != 9) + 2 * (sizeof (r) != 16);
}
int main (void) { return (K1 != 1 || K2 != 2) + 2 * (body () != 1223) + 4 * (nested (1) != 56) + 8 * pack (); }
