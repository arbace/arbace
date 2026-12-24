// A friend defined in the class, found by argument-dependent lookup alone ([class.friend]/7, [basic.lookup.argdep]/4), has the
// access; a namespace's template of the same name and shape has not.
// expected: 1 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; template <class T> friend constexpr bool adl(T t) { return requires { t.p; }; } };
namespace m { template <class T> constexpr bool adl(T t) { return requires { t.p; }; } }
constexpr int out[] = {adl(A{}), m::adl(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
