// A friend is an entity: its parameter types. A befriends the template h(T, int), not the overload h(T, long) of the same name
// ([temp.friend]/1.3: the friend names the templates its declaration redeclares).
// expected: 1 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; template <class T> friend constexpr bool h(T, int); };
template <class T> constexpr bool h(T t, int) { return requires { t.p; }; }
template <class T> constexpr bool h(T t, long) { return requires { t.p; }; }
constexpr int out[] = {h(A{}, 0), h(A{}, 0L)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
