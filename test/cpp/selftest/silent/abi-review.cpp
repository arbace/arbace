// a32a3ed's review of 9679b7ae7f, the calling convention (h/pd1, g7/i128, g8/mf): a class whose first eightbyte is padding alone
// passed and returned by its second, a double (clang's getDirect at offset 8; refused by name at 9679b7ae7f); a class of one __int128,
// INTEGER in both eightbytes (its upper half lost at 9679b7ae7f, the value 0 13 here between two functions of ours); a member function
// pointer when one integer register is left, byval (written as its {i64, i64} at 9679b7ae7f, which the back end splits). The .sig as
// clang's X86_64ABIInfo gives it, written for this row from the psABI and clang's rules, not yet run through clang++.
#include <stdio.h>
struct Less {};
struct D { Less c; double d; };
struct S { __int128 v; };
struct Z { int g(); };
typedef int (Z::*M)();
int Z::g() { return 1; }
D dbl(D x) { x.d *= 2; return x; }
S add(S s, int k) { s.v += k; return s; }
int mf(int a, int b, int c, int d, int e, M m, int k) { return (m == &Z::g) * 100 + e * 10 + k; }
int main() {
  D d; d.d = 4;
  S s; s.v = ((__int128)5 << 64) + 6;
  s = add(s, 7);
  printf("%d %ld %ld %d\n", (int)dbl(d).d, (long)(s.v >> 64), (long)s.v, mf(1, 2, 3, 4, 5, &Z::g, 6));
  return 0;
}
