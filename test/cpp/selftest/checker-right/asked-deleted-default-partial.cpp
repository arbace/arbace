template <class T> T &&dv() noexcept; template <class...> struct MV { typedef void t; }; template <class... T> using V = typename MV<T...>::t;
#define Q(N, ...) template <class A, class = void> struct N { enum { v = 0 }; }; template <class A> struct N<A, V<decltype(__VA_ARGS__)>> { enum { v = 1 }; };
struct Cr { const int &r; }; Q(val, A()) Q(brc, A{}) Q(asg, dv<A &>() = dv<A>()) Q(cop, A(dv<const A &>())) Q(nw, new A) Q(nwa, new A[2])
struct H { Cr c; };
int main() { return val<Cr>::v + brc<Cr>::v * 2 + asg<Cr>::v * 4 + cop<Cr>::v * 8 + nw<Cr>::v * 16 + nwa<Cr>::v * 32 + (val<H>::v + brc<H>::v) * 64; }
