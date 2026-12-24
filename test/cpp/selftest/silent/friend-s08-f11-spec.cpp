// A friend specialization z<A> of the template z(T): z<A> has the access, another specialization of it (z<W>, which asks through
// W's A) has not, nor a template z(T, int) of the same name ([temp.friend]/1.2).
// expected: 1 0 0
extern "C" int printf(const char *, ...);
template <class T> constexpr bool z(T t);
template <class T> constexpr bool z(T t, int) { return requires { t.p; }; }
struct A { private: int p = 1; friend constexpr bool z<>(A); };
struct W { A a; };
template <class T> constexpr bool z(T t) { if constexpr (requires { t.a; }) return requires { t.a.p; }; else return requires { t.p; }; }
constexpr int out[] = {z(A{}), z(W{}), z(A{}, 0)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
