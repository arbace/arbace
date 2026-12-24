// a32a's review of cpp-friends-1224 at 206aeb9495, its b/h6 (cpp-friends-review-1224.md), with a destructor that is not constexpr so that
// both compilers take it (main's word: b/h6's implicit destructor is constexpr, which clang++ 23 refuses to befriend as written; g++ 15.2
// prints 0 0 0): a friend constructor, destructor or conversion function befriends that member alone, not M's other members.
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct M { template<class T> bool g(T t) { return requires { t.p; }; } M(int) {} ~M(); };
M::~M() {}
struct A { private: int p = 1; friend M::M(int); };
struct B { private: int p = 1; friend M::~M(); };
struct M2 { template<class T> bool g(T t) { return requires { t.p; }; } M2(int) {} operator int(); };
M2::operator int() { return 0; }
struct C { private: int p = 1; friend M2::operator int(); };
int main() { M m(1); M2 q(1); out(m.g(A()), m.g(B()), q.g(C())); }
