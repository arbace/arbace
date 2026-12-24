// (s10 anew, a) The member of every M<U> as a friend, `template <class U> template <class T> friend ... M<U>::ok(T)`
// ([temp.friend]/5): M<int>::ok and M<char>::ok have the access, N::ok of the same name and shape not ([class.friend]/4).
// expected: 1 1 0
extern "C" int printf(const char *, ...);
template <class U> struct M { template <class T> static constexpr bool ok(T t) { return requires { t.p; }; } };
struct N { template <class T> static constexpr bool ok(T t) { return requires { t.p; }; } };
struct A { private: int p = 1; template <class U> template <class T> friend constexpr bool M<U>::ok(T); };
constexpr int out[] = {M<int>::ok(A{}), M<char>::ok(A{}), N::ok(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
