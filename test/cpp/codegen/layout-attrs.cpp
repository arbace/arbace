// layouts at run time: alignas on an empty class, a [[no_unique_address]] member with a virtual base (the next member stood on it), a base that is no POD
// by a member initializer or an attribute, its tail reused (cpp-pack-1223)
#include <cstdio>
#include <cstddef>
struct alignas(8) Z {}; struct D { char c; Z z; }; struct ZB : Z { char c; };
struct VB { long l = 5; char c = 6; }; struct P : virtual VB { char x = 7; }; struct A2 { [[no_unique_address]] P p; char d = 8; };
struct EA { [[no_unique_address]] int i = 1; [[no_unique_address]] char c = 2; }; struct F1 : EA { char d = 3; }; struct F0 { EA m; char c = 4; }; struct F2 : F0 { char d = 5; };
template <class T> long gap(T *a) { return (char *)(a + 1) - (char *)a; }
int main() {
  Z z[3]; printf("%ld %zu %zu\n", gap(z), sizeof(D), sizeof(ZB)); printf("%ld\n", (long)((char *)&z[2] - (char *)&z[0]));
  A2 a; a.d = 9; printf("%ld %d %d %d %zu\n", a.p.l, a.p.c, a.p.x, a.d, sizeof(A2)); a.p.c = 1; a.p.l = -1; printf("%d %d\n", a.d, a.p.x);
  F1 f; EA &e = f; e.c = 7; f.d = 9; printf("%d %d %d %zu %zu\n", e.i, e.c, f.d, sizeof(F1), offsetof(F1, d));
  F2 g; g.d = 1; g.c = 2; printf("%d %d %d %d %zu\n", g.m.i, g.m.c, g.c, g.d, sizeof(F2)); return 0; }
