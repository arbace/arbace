// cpp-extern-local-1224: a block-scope extern declaration defines no variable ([basic.def]/2.3) and is not initialized, so an
// extern reference there names the namespace's reference; the checker had default-initialized it, refusing each with "a non-const
// reference to a temporary" (main's r1.C:98 and its neighbours); g++ 15.2 and clang++ 23 take every line (the queue's 44ea9996da)
// judged: all
struct S { int v; };
int zz0 = 3; int &zz = zz0;
S s0{5}; S &s = s0;
int g(int x) { return x + 1; }
int (&fr)(int) = g;
namespace n { int w = 5; int &q = w; int h() { extern int &q; return q; } }
int f1() { extern int &zz; int &r = zz; r = 4; return zz0; }
int f2() { extern S &s; return s.v; }
int f3() { extern int (&fr)(int); return fr(4); }
int f4() { auto l = [] { extern int &zz; return zz; }; return l(); }
template <class T> T f5() { extern int &zz; return T(zz); }
int f6() { return f5<int>(); }
