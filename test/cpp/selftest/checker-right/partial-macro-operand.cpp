// A partial specialization a macro writes, its argument's decltype naming the parameter: `*dv<A>()` and `dv<A>().x` ill-formed for some A
// are substitution failures, the primary chosen ([temp.spec.partial.match]/2 with [temp.deduct.general]/8), not the declaration's error
template <class T> T &&dv() noexcept; template <class...> using V = void; struct S { int x; };
#define Q(N, ...) template <class A, class = void> struct N { enum { v = 0 }; }; template <class A> struct N<A, V<decltype(__VA_ARGS__)>> { enum { v = 1 }; };
Q(star, *dv<A>()) Q(dot, dv<A>().x) Q(arrow, dv<A>()->x)
static_assert(star<int *>::v == 1 && star<int>::v == 0 && dot<S>::v == 1 && dot<int>::v == 0 && arrow<S *>::v == 1 && arrow<S>::v == 0, "");
int main() { return star<int>::v + dot<int>::v + arrow<S>::v; }
