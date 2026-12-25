// cpp-loud-1224: static data members and an extern variable are initialized in the order of their definitions ([basic.start.dynamic]/2), not of their
// declarations: e reads zeros
extern "C" int printf(const char *, ...);
int n; int next(int k) { printf("i%d ", k); return ++n * 10 + k; }
struct D { int v; D(int k) : v(next(k)) {} ~D() { printf("~%d ", v); } };
struct S { static int k; static D d; static const int c; static inline int in = next(1); struct I { static D dd; }; static int plain; };
extern int x; int e = S::k + S::c + x + S::plain;
D S::I::dd(2); int S::plain; int x = next(3);
template <class T> struct Q { static int q; static D qd; }; template <> int Q<int>::q = next(4); template <> D Q<int>::qd(5);
int f = S::k; const int S::c = next(6); int S::k = next(7) + S::c; D S::d(8); int g = S::d.v + S::k;
namespace N { struct M { static int m; }; int h = M::m; } int N::M::m = next(9);
thread_local int tl = next(10);
int main() { printf("\n%d %d %d %d %d %d %d %d\n", e, f, g, N::h, S::in, Q<int>::q, Q<int>::qd.v, tl); return 0; }
