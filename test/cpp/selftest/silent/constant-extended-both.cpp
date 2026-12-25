// cpp-owed-4-1225 joined with cx2-assert-1225: a static object's own temporaries (they live as long as it) beside those that a reference in a constexpr function called from its initializer extends (they end with the block); Early() reads the objects before their dynamic initialization would have run; clang++ 23's output, g++ 15.2 crashes on the ?:
extern "C" int printf(const char *, ...);
struct Log { int v = 0; constexpr void put(int i) { v = v * 10 + i; } };
struct C { Log *l; int i; constexpr C(Log *l, int i) : l(l), i(i) {} constexpr ~C() { l->put(i); } };
struct K { int a, b; }; struct R { const K &k; const int &n; const K *p; };
K gk = {9, 9}; int g[4] = {1, 2, 3, 4};
constexpr K mk(int a) { return {a, a + 1}; }
constexpr int run(bool b) { Log l; { const C &k = b ? static_cast<const C &>(C(&l, 1)) : static_cast<const C &>(C(&l, 2)); const C &m = C(&l, 3); l.put(5); } return l.v; }
constexpr int *at(bool b) { const K &k = b ? static_cast<const K &>(K{1, 2}) : static_cast<const K &>(mk(2)); return &g[k.a]; }
struct Early { Early(); };
extern const K &two; extern const int &three; extern const R r; extern int *const q; extern const K &arm;
Early early;
const K &one = K{run(true), run(false)};
const K &two = static_cast<const K &>(mk(run(true)));
const int &three = mk(run(false)).b;
const R r = {K{run(true), 7}, run(false), &gk};
int *const q = at(true);
const K &arm = sizeof(int) == 4 ? static_cast<const K &>(K{run(true), 8}) : static_cast<const K &>(mk(9));
Early::Early() { printf("%d %d %d %d %d %d %d %d %d\n", two.a, two.b, three, r.k.a, r.k.b, r.n, r.p->a, *q, arm.a); }
int main() { printf("%d %d %d %d %d %d %d %d %d %d %d\n", one.a, one.b, two.a, two.b, three, r.k.a, r.k.b, r.n, r.p->a, *q, arm.a); }
