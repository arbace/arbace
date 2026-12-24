// A friend class template befriends its every specialization; a friend specialization D<int> befriends that one alone
// ([temp.friend]/1, /3).
// expected: 1 1 1 0
extern "C" int printf(const char *, ...);
template <class> struct C; template <class> struct D;
struct A { private: int p = 1; template <class> friend struct C; friend struct D<int>; };
template <class U> struct C { template <class T> static constexpr bool ok(T t) { return requires { t.p; }; } };
template <class U> struct D { template <class T> static constexpr bool ok(T t) { return requires { t.p; }; } };
constexpr int out[] = {C<int>::ok(A{}), C<char>::ok(A{}), D<int>::ok(A{}), D<char>::ok(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
