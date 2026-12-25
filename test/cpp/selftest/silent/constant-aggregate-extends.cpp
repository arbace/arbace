// cpp-adl-off-1225: in a constant expression, the temporaries that an aggregate's reference members bind live as long as the aggregate and end among the block's locals ([class.temporary]/6; a32a's reading): they never ended, one in an arm of ?: with the full-expression. g++ 15.2's run-time output, both lines: it crashes on the constants, and clang++ 23 ends R{C(...)}'s in copy and bindings early
extern "C" int printf(const char *, ...);
struct Log { int v = 0; constexpr void put(int i) { v = v * 10 + i; } };
struct C { Log *l; int i; constexpr C(Log *l, int i) : l(l), i(i) {} constexpr C(const C &o) : l(o.l), i(o.i + 3) {} constexpr ~C() { l->put(i); } }; using CR = const C &; struct D { C c, d; };
struct R { CR r; int k = 0; }; struct RR { R a; CR b; }; struct N { const R &n; }; struct X { C &&x; };
constexpr CR id(CR c) { return c; } constexpr C mk(Log *l, int i) { return C(l, i); } constexpr int get(const R &r) { return r.r.i; } constexpr bool yes(CR c) { return true; } constexpr R ret(CR c) { return {c}; }
constexpr int list(int n) { Log l; { R r{C(&l, n)}; l.put(5); } return l.v; }
constexpr int arm(bool b) { Log l; { R r{b ? static_cast<CR>(C(&l, 1)) : id(C(&l, 2))}; l.put(5); } return l.v; }
constexpr int part() { Log l; { R r{D{{&l, 1}, {&l, 2}}.c}; X x{mk(&l, 3)}; l.put(5); } return l.v; }
constexpr int two() { Log l; { C a(&l, 1); RR r{{C(&l, 2)}, C(&l, 3)}; C b(&l, 4); l.put(5); } return l.v; }
constexpr int copy() { Log l; { R r = R{C(&l, 1)}; R s = r; l.put(s.r.i + 5); } return l.v; }
constexpr int inner() { Log l; { const R &r = R{C(&l, 1)}; N n{R{C(&l, 2)}}; l.put(5); } return l.v; }
constexpr int array() { Log l; { R r[2]{{C(&l, 1)}, {C(&l, 2)}}; l.put(5); } return l.v; }
constexpr int argument() { Log l; { int i = get(R{C(&l, 1)}); l.put(5); i += get({C(&l, 2)}); l.put(i + 3); } return l.v; }
constexpr int heap() { Log l; { R *r = new R{C(&l, 1)}; l.put(5); delete r; } return l.v; }
constexpr int result() { Log l; { R r = ret(C(&l, 1)); l.put(5); } return l.v; }
constexpr int members() { Log l; { struct S { int i; constexpr S(Log *l) : i(get(R{C(l, 1)})) { l->put(5); } } s(&l); l.put(6); } return l.v; }
constexpr int bindings() { Log l; { auto [x, k] = R{C(&l, 1)}; auto &&[y, m] = R{C(&l, 2)}; l.put(5); } return l.v; }
constexpr int ranges() { Log l; for (int i : (int[2]){1, 2}) { R r{C(&l, i)}; l.put(5); } return l.v; }
template <int... I> void show() { ((printf("%d ", I)), ...); printf("\n"); }
int main() {
  show<list(1), arm(true), arm(false), part(), two(), copy(), inner(), array(), argument(), heap(), result(), members(), bindings(), ranges()>();
  volatile bool t = true;
  printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", list(t), arm(t), arm(!t), part(), two(), copy(), inner(), array(), argument(), heap(), result(), members(), bindings(), ranges());
}
