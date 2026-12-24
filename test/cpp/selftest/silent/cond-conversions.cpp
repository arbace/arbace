// cpp-checker-cond-1224 (a32a's review): the conditional operator's class operands by their conversion functions -- to a reference
// to the other glvalue's type, the result that glvalue ([expr.cond]/4.1: c7, c8, a copy assigned before), to pointers ([over.built]/27:
// two closures, c11, c12's composite B *) -- and a subscript's class operand of a non-const and a const conversion function (s1);
// g++ 15.2's and clang++ 23's values
extern "C" int printf(const char *, ...);
int b = 1; int g = 6; int ga[2] = {5, 6};
struct X { int v; }; struct CX { X &r; operator X &() { return r; } }; struct CI { int &r; operator int &() { return r; } };
struct P { operator int *() { return &g; } }; struct Q { operator int *() { return 0; } };
struct B { int v; }; struct D : B { }; D gd; struct PB { operator B *() { return &gd; } }; struct PD { operator D *() { return &gd; } };
struct S { operator int *() { return ga; } operator const int *() const { return ga; } };
int main() {
  X i{1}, k{2}; CX c{i}; (b ? c : k).v = 9;
  int m = 1, n = 2; CI ci{m}; (b ? ci : n) = 7;
  int l = (b ? [] { return 3; } : [] { return 4; })();
  P p; Q q; PB pb; PD pd; gd.v = 8; S s;
  printf("%d %d %d %d %d %d %d\n", i.v, k.v, m, n, l, *(b ? p : q), (b ? pb : pd)->v);
  printf("%d\n", s[1]);
}
