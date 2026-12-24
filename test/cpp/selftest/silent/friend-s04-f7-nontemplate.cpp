// A non-template friend befriends that function alone: the function template ov(T, char) of its name is no friend
// ([temp.friend]/1.4: a non-template friend declaration names a non-template function); from main's review w/w3 (k3).
// expected: 1 0
extern "C" int printf(const char *, ...);
struct A { private: int p = 1; friend constexpr int ov(A, int); };
constexpr int ov(A a, int) { return requires { a.p; } && a.p; }
template <class T> constexpr int ov(T t, char) { return requires { t.p; }; }
constexpr int out[] = {ov(A{}, 0), ov(A{}, 'a')};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
