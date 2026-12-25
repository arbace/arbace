template <class T> T &&dv() noexcept; template <class...> using V = void;
#define Q(N, ...) template <class A, class = void> struct N { enum { v = 0 }; }; template <class A> struct N<A, V<decltype(__VA_ARGS__)>> { enum { v = 1 }; };
Q(star, *dv<A>())
int main() { int i = 0; return *i; } // error: indirection requires pointer operand
