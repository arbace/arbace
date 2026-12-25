// cpp-adl-off-1225: in a constant expression, the temporaries of a condition, a loop's step, a switch's value and each mem-initializer end with that full-expression ([intro.execution]/5, [class.temporary]/4): with the function, or no constant
extern "C" int printf(const char *, ...);
struct Log { int v = 0; constexpr void put(int i) { v = v * 10 + i; } };
struct C { Log *l; int i; constexpr C(Log *l, int i) : l(l), i(i) {} constexpr ~C() { l->put(i); } }; using CR = const C &; struct A { C a[2]; constexpr const A &self() const { return *this; } };
constexpr bool yes(CR c) { return c.i > 0; }
constexpr int if_(bool b) { Log l; if (b && yes(C(&l, 1))) l.put(5); else l.put(6); return l.v; }
constexpr int while_() { Log l; int i = 2; while (yes(C(&l, i--))) l.put(5); return l.v; }
constexpr int do_() { Log l; int i = 2; do l.put(5); while (yes(C(&l, i--))); return l.v; }
constexpr int for_() { Log l; for (int i = 2; yes(C(&l, i)); yes(C(&l, i + 2)), i--) l.put(5); return l.v; }
constexpr int switch_() { Log l; switch (C(&l, 1).i) { case 1: l.put(5); } return l.v; }
constexpr int ifinit() { Log l; if (const C &c = C(&l, 1); yes(C(&l, 2))) l.put(5); return l.v; }
constexpr int range() { Log l; for (const C &x : A{{{&l, 1}, {&l, 2}}}.a) l.put(x.i + 6); l.put(5); return l.v; }
constexpr int range23() { Log l; for (const C &x : A{{{&l, 1}, {&l, 2}}}.self().a) l.put(x.i + 6); l.put(5); return l.v; }
constexpr int ret(Log &l) { return yes(C(&l, 1)) ? 7 : 8; } constexpr int retl() { Log l; { C c(&l, 2); int i = ret(l); l.put(i); } return l.v; }
template <int... I> void show() { ((printf("%d ", I)), ...); printf("\n"); }
struct B { int b; constexpr B(int b) : b(b) {} }; struct M : B { Log *l; int i, j; constexpr M(Log *l) : B(yes(C(l, 1))), l(l), i(yes(C(l, 2))), j(yes(C(l, 3))) { l->put(5); } constexpr M(Log *l, int) : M((yes(C(l, 4)), l)) { l->put(6); } };
constexpr int inits() { Log l; { M m(&l); l.put(m.b + m.i + m.j + 3); } return l.v; } constexpr int delegate() { Log l; { M m(&l, 0); l.put(7); } return l.v; }
constexpr const int &gr = 5; struct G { const int &r; }; constexpr G gg{7}; constexpr int gsum() { int r = gr; { r = r * 10 + gg.r; } r = r * 10 + gr; return r * 10 + gg.r; }
int main() { show<if_(true), if_(false), while_(), do_(), for_(), switch_(), ifinit(), range(), range23(), retl(), inits(), delegate()>(); constexpr int g = gsum(); printf("%d\n", g); volatile bool t = true; printf("%d %d %d %d %d %d %d %d %d %d %d %d %d\n", if_(t), if_(!t), while_(), do_(), for_(), switch_(), ifinit(), range(), range23(), retl(), gsum(), inits(), delegate()); }
