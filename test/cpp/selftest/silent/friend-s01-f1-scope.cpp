// A friend is an entity: its scope. A befriends the function template ::is, not n::is of the same shape ([class.friend]/2,
// [namespace.memdef]/3: an unqualified friend declaration names a member of the innermost enclosing namespace).
// expected: 1 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; template <class T> friend constexpr bool is(T); };
template <class T> constexpr bool is(T t) { return requires { t.p; }; }
namespace n { template <class T> constexpr bool is(T t) { return requires { t.p; }; } }
constexpr int out[] = {is(A{}), n::is(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
