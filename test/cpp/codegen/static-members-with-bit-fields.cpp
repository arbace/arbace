// cpp-diff-6-1224: objects of static storage that are constants are so before any initializer runs ([basic.start.static]/2): a bit-field with
// a default member initializer, and a pointer to member function of a second base, had left them to be filled at the program's start
extern "C" int printf(const char *, ...);
struct B { int x = 1; int bf : 3 = 2; }; extern B g1; int e1 = g1.x * 10 + g1.bf; B g1;
struct C { int bf : 3 = 2; int : 2; unsigned z : 9 = 300; }; extern C g2; int e2 = g2.bf + g2.z; C g2;
struct F { int x; int bf : 3; constexpr F() : x(1), bf(-2) {} }; extern F g3; int e3 = g3.x * 10 + g3.bf; F g3;
struct G { int x = 1; int u : 4 = 0; int w : 4 = 5; }; extern G g4; int e4 = g4.x * 10 + g4.u + g4.w; G g4;
struct D : B { int y = 3; int c : 5 = 9; }; extern D g5; int e5 = g5.x + g5.bf + g5.y + g5.c; D g5;
struct K { virtual int a() { return 1; } int p = 3; }; struct L { virtual int b() { return 4; } int y = 6; int nb() { return y; } };
struct M : K, L { int nc() { return p + y; } };
struct H { int k; int (M::*f)(); int bf : 5; };
extern H t[]; int e6 = t[0].k + t[1].k * 10 + t[1].bf; H t[] = {{1, &M::nc, 1}, {2, &L::nb, -4}, {3, &L::b, 5}, {4, &K::a, 6}, {5, nullptr, 7}};
int (M::*lone)() = &L::nb;
// a named bit-field left without a value makes the object no constant: g++ and clang++ fill it at the start, after e7
struct N { int x = 1; unsigned c : 5; }; extern N g7; int e7 = g7.x; N g7;
// so does one in a base, a member, an array's element, or a class with a vtable, whatever its constructor sets
struct O { unsigned c : 5; constexpr O() {} }; struct Q : O { int y = 3; constexpr Q() {} }; extern Q g8; int e8 = g8.y; Q g8;
struct R { O o[2]; int y = 4; constexpr R() {} }; extern R g9; int e9 = g9.y; R g9; struct T { virtual int f() { return 1; } unsigned c : 5; constexpr T() {} }; T g10;
int main() {
  M m;
  printf("%d %d %d %d %d %d %d %d %d %d\n", e1, e2, e3, e4, e5, e6, e7, e8, e9, g10.f());
  for (int i = 0; i < 5; i++) printf("%d %d %d\n", t[i].k, t[i].bf, t[i].f ? (m.*t[i].f)() : -1);
  printf("%d\n", (m.*lone)());
}
