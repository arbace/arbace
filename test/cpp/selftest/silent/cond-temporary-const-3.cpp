// cx2-assert-1225: in a constant expression, the arm of ?: that ran decides (a32a's reading): a call's argument in it dies with the full-expression, though the other arm leaves the reference a temporary; the order each object ended in. clang++ 23's output, g++ 15.2 crashes on the ?:
extern "C" int printf(const char *, ...);
struct Log { int v = 0; constexpr void put(int i) { v = v * 10 + i; } };
struct C { Log *l; int i; constexpr C(Log *l, int i) : l(l), i(i) {} constexpr C(const C &o) : l(o.l), i(o.i + 3) {} constexpr ~C() { l->put(i); } }; struct D { C c; }; struct A { C a[2]; };
constexpr const C &id(const C &c) { return c; } constexpr C mk(Log *l, int i) { return C(l, i); } constexpr const C *at(const C &c) { return &c; }
constexpr int call(bool b) { Log l; { const C &k = b ? id(C(&l, 1)) : static_cast<const C &>(C(&l, 2)); l.put(5); } return l.v; }
constexpr int pointer(bool b) { Log l; { const C &k = b ? *at(C(&l, 1)) : static_cast<const C &>(C(&l, 2)); l.put(5); } return l.v; }
constexpr int result(bool b) { Log l; { const C &k = b ? static_cast<const C &>(mk(&l, 1)) : id(mk(&l, 2)); l.put(5); } return l.v; }
constexpr int part(bool b) { Log l; { const C &k = b ? static_cast<const D &>(D{{&l, 1}}).c : id(D{{&l, 2}}.c); l.put(5); } return l.v; }
constexpr int nested(bool b, bool d) { Log l; { const C &k = b ? (d ? id(C(&l, 1)) : static_cast<const C &>(C(&l, 2))) : static_cast<const C &>(C(&l, 3)); l.put(5); } return l.v; }
constexpr int inner(bool b) { Log l; { const C &k = b ? static_cast<const C &>(C(id(C(&l, 1)))) : id(C(&l, 2)); l.put(5); } return l.v; }
constexpr int again(Log &l, int n) { const C &k = n ? static_cast<const C &>(C(&l, again(l, n - 1) + n)) : id(C(&l, 9)); l.put(5); return n; }
constexpr int recursive() { Log l; again(l, 2); return l.v; }
template <int... I> void show() { ((printf("%d ", I)), ...); printf("\n"); }
int main() {
  show<call(true), call(false), pointer(true), pointer(false), result(true), result(false), part(true), part(false), nested(true, true), nested(true, false), nested(false, true), inner(true), inner(false), recursive()>();
  volatile bool t = true, f = false;
  printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", call(t), call(f), pointer(t), pointer(f), result(t), result(f), part(t), part(f), nested(t, t), nested(t, f), nested(f, t), inner(t), inner(f), recursive());
}
