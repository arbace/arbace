// A friend specialization z<A> of a constexpr function template declared before the template's definition ([temp.friend]/1.3): the call z(A{})
// is the template's specialization, defined by then, with A's access; z<W> has not, nor z(T, int) (silent/friend-s08-f11-spec.cpp)
template <class T> constexpr bool z(T t);
template <class T> constexpr bool z(T t, int) { return requires { t.p; }; }
struct A { private: int p = 1; friend constexpr bool z<>(A); };
struct W { A a; };
template <class T> constexpr bool z(T t) { if constexpr (requires { t.a; }) return requires { t.a.p; }; else return requires { t.p; }; }
static_assert(z(A{}) && !z(W{}) && !z(A{}, 0), "");
int main() { return z(W{}); }
