// A member of another class as a friend: M::ok, not N::ok of the same name and shape ([class.friend]/4).
// expected: 1 0
extern "C" int printf(const char *, ...);
struct M { template <class T> static constexpr bool ok(T t); };
struct N { template <class T> static constexpr bool ok(T t) { return requires { t.p; }; } };
struct A { private: int p = 1; template <class T> friend constexpr bool M::ok(T); };
template <class T> constexpr bool M::ok(T t) { return requires { t.p; }; }
constexpr int out[] = {M::ok(A{}), N::ok(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
