// A partial specialization whose argument's decltype names its parameter, `*dv<A>()`, `dv<A>().x`, `H<A>()(...)`: dependent at its
// declaration, no sure error there, so it is declared and matched where the operand is well-formed ([temp.res.general]/6, [temp.spec.partial.match]/2)
template <class T> T &&dv() noexcept; template <class...> using V = void; struct S { int x; }; template <class T> struct H { int operator()(T) const; };
template <class A, class = void> struct star { enum { v = 0 }; }; template <class A> struct star<A, V<decltype(*dv<A>())>> { enum { v = 1 }; };
template <class A, class = void> struct dot { static constexpr int v = 0; }; template <class A> struct dot<A, V<decltype(dv<A>().x)>> { static constexpr int v = 1; };
template <class A, class = void> struct call { static constexpr int v = 0; }; template <class A> struct call<A, V<decltype(H<A>()(dv<A>()))>> { static constexpr int v = 1; };
static_assert(star<int *>::v == 1 && star<int>::v == 0 && dot<S>::v == 1 && dot<int>::v == 0 && call<int>::v == 1, "");
int main() { return star<int>::v; }
