// cx2-assert-1225: in a constant expression, a temporary that a reference extends is destroyed among the block's locals, in the reverse order of construction ([class.temporary]/6; a32a's reading): it had ended after them all
extern "C" int printf(const char *, ...);
struct Log { int v = 0; constexpr void put(int i) { v = v * 10 + i; } };
struct C { Log *l; int i; constexpr C(Log *l, int i) : l(l), i(i) {} constexpr ~C() { l->put(i); } }; struct D { C c, d; }; using T = C[2]; struct R { const C &r; };
constexpr int after() { Log l; { C c(&l, 3); const C &k = C(&l, 2); l.put(5); } return l.v; }
constexpr int before() { Log l; { const C &k = C(&l, 2); C c(&l, 3); l.put(5); } return l.v; }
constexpr int between() { Log l; { C a(&l, 1); const C &k = C(&l, 2); C b[2]{{&l, 3}, {&l, 4}}; C &&m = C(&l, 6); C c(&l, 7); l.put(5); } return l.v; }
constexpr int parts() { Log l; { C a(&l, 1); const C &k = D{{&l, 2}, {&l, 3}}.c; const T &t = T{{&l, 4}, {&l, 6}}; C b(&l, 7); l.put(5); } return l.v; }
constexpr int nested() { Log l; { const C &k = C(&l, 1); { C b(&l, 2); const C &m = C(&l, 3); l.put(5); } C c(&l, 4); } return l.v; }
constexpr int early(int n) { Log l; [&] { C a(&l, 1); const C &k = C(&l, 2); if (n) return; C b(&l, 3); l.put(5); }(); return l.v; }
constexpr int loop() { Log l; for (int i = 1; i < 4; i++) { C a(&l, i); const C &k = C(&l, i + 5); if (i == 2) continue; l.put(5); } return l.v; }
int main() {
  constexpr int a = after(), b = before(), c = between(), d = parts(), e = nested(), f = early(0), g = early(1), h = loop();
  printf("%d %d %d %d %d %d %d %d\n", a, b, c, d, e, f, g, h);
  int (*volatile p)() = after, (*volatile q)() = parts; printf("%d %d %d\n", p(), q(), loop());
}
