// A friend class is an entity: ::S, not m::S nor a class G whose member has the friend's member's name; a class nested in the
// friend class has the access too ([class.friend]/2, CWG 372: its members are member declarations of the befriended class);
// from main's review w/w3 (k4-k7).
// expected: 0 1 1 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; friend struct S; };
namespace m { struct S { template <class T> static constexpr int f(T t) { return requires { t.p; }; } }; }
struct S { template <class T> static constexpr int f(T t) { return requires { t.p; }; }
           struct I { template <class T> static constexpr int f(T t) { return requires { t.p; }; } }; };
struct G { template <class T> static constexpr int S(T t) { return requires { t.p; }; } };
constexpr int out[] = {m::S::f(A{}), S::f(A{}), S::I::f(A{}), G::S(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
