// A member of a class template's specialization as a friend: M<int>::ok, not M<char>::ok ([class.friend]/4, [temp.friend]/1).
// expected: 1 0
extern "C" int printf(const char *, ...);
template <class U> struct M { template <class T> static constexpr bool ok(T t) { return requires { t.p; }; } };
struct A { private: int p = 1; template <class T> friend constexpr bool M<int>::ok(T); };
constexpr int out[] = {M<int>::ok(A{}), M<char>::ok(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
