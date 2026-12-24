// a32a's review of cpp-friends-1224 at 206aeb9495, its a/t06 (cpp-friends-review-1224.md); at C++23 clang 1 0 5 11 ; gxx 1 0 5 11 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct M { bool f(int); template<class T> bool g(T t) { return requires { t.p; }; } ; M(); ~M(); operator int(); static int c; }; struct A { private: int p = 1; friend bool M::f(int); friend M::M(); friend M::~M(); friend M::operator int(); }; int M::c = 0; bool M::f(int) { A a; return requires { a.p; } && a.p; } M::M() { c += A().p; } M::~M() { c += A().p * 10; } M::operator int() { return A().p * 5; } int main() { { M m; out(m.f(1), m.g(A()), (int)m); } out(M::c); }
