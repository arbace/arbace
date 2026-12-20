// std: gnu++20
// queue 872: elided braces, trailing commas, commas in template arguments and parentheses
// text: {:type 1, :init 1, :lambda 1}
struct A { int x, y; }; struct B { A a; int z; }; struct C { B b[2]; };
int p[2][2] = {1, 2, 3, 4};
int q[2][2] = {{1, 2}, {3}};
B b1 = {1, 2, 3}; B b2 = {{1, 2}, 3}; B b3 = {{1}, 3}; B b4 = {1}; B b5{}; B b6 = {{}, 3};
C c = {1, 2, 3, 4, 5}; char s[] = {"abc"}; const char *t[] = {"a", "b" "c",};
template <class... T> int f(T... v) { int r[] = {v..., 0}; return sizeof(r); }
struct V { V(int, int); template <class T> static int g(T) { return 0; } };
int h(int a, int b, int d, int e) { int w[] = {a < b, d > e}; int u[] = {V::g<int>(1), (a, b)}; return w[0] + u[1]; }
auto l = [](auto x) -> const int & { static int y = x; return y; }; auto m = [](int (&a)[2], int) mutable { return a; };
int k[] = {[](int a) { return a; }(1), [] { return 2; }()};
int main() { return 0; }
