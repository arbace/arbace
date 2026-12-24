// Friendship is neither inherited nor transitive ([class.friend]/10): S is A's friend; S2, derived from S, and T, S's friend,
// are not.
// expected: 1 0 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; friend struct S; };
struct S { template <class X> static constexpr bool f(X x) { return requires { x.p; }; } friend struct T; };
struct S2 : S { template <class X> static constexpr bool g(X x) { return requires { x.p; }; } };
struct T { template <class X> static constexpr bool f(X x) { return requires { x.p; }; } };
constexpr int out[] = {S::f(A{}), S2::g(A{}), T::f(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
