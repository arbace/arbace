// cpp-late-init-1224: in a constant evaluation an implicit copy or move, constructor or assignment, runs the operators its subobjects have of their own
// ([class.copy.ctor]/14, [class.copy.assign]/12): the value had been copied whole, the source of a move left as it was.
extern "C" int printf(const char *, ...);
struct Mv { int v = 0; constexpr Mv &operator=(Mv &&o) { v = o.v; o.v = -1; return *this; } constexpr Mv &operator=(const Mv &o) { v = o.v + 100; return *this; } constexpr Mv() = default; constexpr Mv(const Mv &o) : v(o.v + 1000) {} constexpr Mv(Mv &&o) : v(o.v) { o.v = -2; } };
struct Wm { Mv a, b; }; struct Ba : Mv { int i = 1; }; struct De { Ba b; int z = 2; }; struct Ar { Mv m[2]; int k = 0; };
constexpr Wm mm() { Wm x, y; x.a.v = 4; x.b.v = 6; y = static_cast<Wm &&>(x); y.b.v += x.a.v; return y; } constexpr int w1 = mm().b.v;
constexpr int cc() { Wm x, y; x.a.v = 4; x.b.v = 6; y = x; return y.a.v * 1000 + y.b.v; } constexpr int w2 = cc();
constexpr int c3() { Wm x; x.a.v = 4; Wm y(x); return y.a.v; } constexpr int w3 = c3(); constexpr int c4() { Wm x; x.a.v = 4; Wm y(static_cast<Wm &&>(x)); return y.a.v * 10 + x.a.v; } constexpr int w4 = c4();
constexpr int c5() { De x, y; x.b.v = 4; x.z = 9; y = static_cast<De &&>(x); return y.b.v * 100 + y.z * 10 + x.b.v; } constexpr int w5 = c5(); constexpr int c6() { De x; x.b.v = 4; De y(x), z(static_cast<De &&>(x)); return y.b.v + z.b.v * 10 + x.b.v; } constexpr int w6 = c6();
constexpr int c7() { Ar x, y; x.m[1].v = 4; y = x; Ar z(x); return y.m[1].v + z.m[1].v; }
template <int N> struct I { static constexpr int v = N; };
int main() { printf("%d %d %d %d %d %d %d\n", w1, w2, w3, w4, w5, w6, c7()); printf("%d %d\n", I<c3()>::v, I<cc()>::v); }
