// A using-declaration's access is the member's as it names it ([namespace.udecl]/19): B's public r made private in G is no
// stranger's, B's protected q made public in E is, B's p of a private base made public in H is; through B r stays B's public,
// through H (a private base) r is not.
// expected: 0 1 1 1 0
extern "C" int printf(const char *, ...);
struct B { protected: int q = 2; public: int r = 3; int p = 4; };
struct G : B { private: using B::r; };
struct E : B { public: using B::q; };
struct H : private B { public: using B::p; };
template <class T> constexpr bool r_of(T &x) { return requires { x.r; }; }
template <class T> constexpr bool q_of(T &x) { return requires { x.q; }; }
template <class T> constexpr bool p_of(T &x) { return requires { x.p; }; }
constexpr B b{}; constexpr G g{}; constexpr E e{}; constexpr H h{};
constexpr int out[] = {r_of(g), q_of(e), p_of(h), r_of(b), r_of(h)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
