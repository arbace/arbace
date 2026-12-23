// fault-classes-1223: alignments that were dropped or refused: #pragma pack no smaller than a bit-field's own, alignas of a pack expansion,
// of a suffixed and of a computed constant, of a condition's and of a range's variable, and a static member's on its definition alone.
extern "C" int printf(const char *, ...);
#pragma pack(push, 8)
struct A { char c; int a : 3; int b : 5; }; struct B { char c; long l; };
#pragma pack(pop)
template <class... T> struct S { char t; alignas(T...) unsigned char b[32]; }; template <class... T> struct alignas(T...) Q { char c; };
template <class... T> struct G { char t; [[gnu::aligned(alignof(T))...]] char b; }; struct W { char t; [[gnu::aligned(8)]] char b; };
struct D { char t; alignas(0) char b; alignas(16u) char d; alignas(sizeof(long) * 4) char e; }; constexpr int K = 64; struct U { alignas(K) char d; char f; };
struct St { static char s; }; alignas(128) char St::s = 1;
bool at(const void *p, unsigned long n) { return (unsigned long)p % n == 0; }
int deep(int n) {
  int r = 0, w[2] = {3, 4};
  if (alignas(64) int k = n + 1) r += at(&k, 64) * k;
  for (alignas(64) int v : w) r += at(&v, 64) * v;
  char pad[24]; pad[n] = 1; return n ? r + deep(n - 1) : r + pad[0];
}
int main() {
  A x{1, 2, 3}; B y{1, 2};
  printf("%d %d %d %d %d\n", (int)sizeof(A), x.a, x.b, (int)sizeof(B), (int)y.l);
  printf("%d %d %d %d %d %d %d\n", (int)sizeof(S<char, double>), (int)alignof(S<char, double>), (int)alignof(Q<int, long>), (int)sizeof(D), (int)sizeof(U), (int)sizeof(G<int, double>), (int)sizeof(W));
  printf("%d %d\n", at(&St::s, 128), deep(5));
}
