// An overload set of friends: the class befriends h(T, int) and h(T, char), not h(T, long) ([temp.friend]/1.3, one
// declaration each).
// expected: 1 1 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; template <class T> friend constexpr bool h(T, int); template <class T> friend constexpr bool h(T, char); };
template <class T> constexpr bool h(T t, int) { return requires { t.p; }; }
template <class T> constexpr bool h(T t, char) { return requires { t.p; }; }
template <class T> constexpr bool h(T t, long) { return requires { t.p; }; }
constexpr int out[] = {h(A{}, 0), h(A{}, 'a'), h(A{}, 0L)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
