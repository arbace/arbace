// cpp-loud-1224: and one bound to a temporary with a constant value, static too ([class.temporary]/6), through a constexpr pointer or another
// reference, of a class, of a function, of a thread
extern "C" int printf(const char *, ...);
struct S { int z; int a[3]; }; struct B { int b; }; struct D : S, B { int d; }; struct P2 { int x = 1; double y = 2.5; }; int f(int x) { return x + 1; } extern int gi; extern S s; extern int g[3]; extern D d; constexpr int *cp = &gi; constexpr S so{1, {2, 3, 4}};
extern int &c1; extern const int &c2; extern const double &c3; extern const P2 &c4; extern int &c5; extern int &c6; extern B &c7; extern int (&c8)(int); extern const int (&c9)[3]; extern const S &ca; extern int &&cb; extern const char (&cc)[4]; extern int &cd; struct K { static int &k; static const int &t; }; extern const long &ce; extern int *const &cf; extern int (*const &cg)(int);
int early() { return c1 + c2 + (int)c3 + (int)c4.y + c5 + c6 + c7.b + c8(1) + c9[1] + ca.a[2] + cb + cc[1] + cd + K::k + K::t + (int)ce + *cf + cg(2); } int e = early();
int &c1 = g[1]; const int &c2 = 5; const double &c3 = 7; const P2 &c4 = P2(); int &c5 = *cp; int &c6 = c1; B &c7 = d; int (&c8)(int) = f; const int (&c9)[3] = so.a; const S &ca = S{4, {5, 6, 7}}; int &&cb = 9; const char (&cc)[4] = "abc"; constinit int &cd = s.a[2]; int &K::k = gi; const int &K::t = 11; const long &ce = 12; int *const &cf = &gi; int (*const &cg)(int) = f;
int gi = 3; S s = {4, {5, 6, 7}}; int g[3] = {1, 2, 3}; D d = {{8, {9, 10, 11}}, {12}, 13}; thread_local int tl = 4; thread_local int &tr = gi; static thread_local const int &ts = gi;
int &loc() { static int k = 21; static int &r = k; static const int &q = 22; static int &p = g[2]; static const S &w = S{1, {2, 3, 4}}; r += q + p + w.a[0]; return r; } inline int &il() { static int k = 30; static int &r = k; return ++r; } template <class T> T &tm() { static T k = 40; static T &r = k; return ++r; }
int main() {
  printf("%d\n", e); int l1 = loc(), l2 = loc(), i1 = il(), i2 = il(), t1 = tm<int>(), t2 = tm<int>(); printf("%d %d %d %d %d %d\n", l1, l2, i1, i2, t1, t2);
  cb++; c1 = 50; printf("%d %d %d %d %d %d\n", cb, g[1], c6, tr, ts, &c2 == &c2); printf("%d %d %d\n", c4.x, ca.z, &K::k == cp);
}
