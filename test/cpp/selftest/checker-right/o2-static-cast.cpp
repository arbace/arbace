// a static_cast in a substitution, for each cause it is ill-formed beside the well-formed cast like it ([expr.static.cast]/2 to /14)
template <class...> using vt = void; template <class T> T &&dv(); template <class F, class T, class = void> struct is { static const bool v = false; }; template <class F, class T> struct is<F, T, vt<decltype(static_cast<T>(dv<F>()))>> { static const bool v = true; };
struct P { }; struct Pr : private P {}; struct Pt : protected P {}; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Vi : virtual P {}; struct Un {}; struct Cv : private P { Cv(); Cv(const P &); explicit operator P &(); }; struct Dp : Pr { }; struct Mix : private Pu, X2 {}; template <class T> concept up = requires(T &t) { static_cast<P &>(t); };
static_assert(!is<Pr &, P &>::v); // Pr &, P &
static_assert(!is<Pt &, P &>::v); // Pt &, P &
static_assert(is<Pu &, P &>::v); // Pu &, P &
static_assert(!is<Am &, P &>::v); // Am &, P &
static_assert(is<Am &, X1 &>::v); // Am &, X1 &
static_assert(is<Vi &, P &>::v); // Vi &, P &
static_assert(!is<P &, Vi &>::v); // P &, Vi &
static_assert(!is<Un &, P &>::v); // Un &, P &
static_assert(!is<Pr *, P *>::v); // Pr *, P *
static_assert(is<Pu *, P *>::v); // Pu *, P *
static_assert(!is<P *, Pr *>::v); // P *, Pr *
static_assert(is<P *, Pu *>::v); // P *, Pu *
static_assert(!is<P *, Vi *>::v); // P *, Vi *
static_assert(!is<P *, Am *>::v); // P *, Am *
static_assert(is<X1 *, Am *>::v); // X1 *, Am *
static_assert(!is<Pr &, void *>::v); // Pr &, void *
static_assert(is<Pr *, void *>::v); // Pr *, void *
static_assert(is<void *, Pr *>::v); // void *, Pr *
static_assert(is<Pr &, const Pr &>::v); // Pr &, const Pr &
static_assert(is<Pr &, Pr>::v); // Pr &, Pr
static_assert(is<Pr, Pr &&>::v); // Pr, Pr &&
static_assert(!is<const Pu &, P &>::v); // const Pu &, P &
static_assert(is<Pu &, const P &>::v); // Pu &, const P &
static_assert(is<Pu, P &&>::v); // Pu, P &&
static_assert(!is<Pr, P &&>::v); // Pr, P &&
static_assert(!is<Dp &, P &>::v); // Dp &, P &
static_assert(is<Dp &, Pr &>::v); // Dp &, Pr &
static_assert(is<Pu, P>::v); // Pu, P
static_assert(!is<Pr &, int>::v); // Pr &, int
static_assert(is<P, Cv>::v); // P, Cv
static_assert(!is<Pr, P>::v); // Pr, P
static_assert(!is<P &, Pr &>::v); // P &, Pr &
static_assert(!is<P &, Am &>::v); // P &, Am &
static_assert(is<Pu &, P &&>::v); // Pu &, P &&
static_assert(!is<Pr, const P &>::v); // Pr, const P &
static_assert(!is<int P::*, int Pr::*>::v); // int P::*, int Pr::*
static_assert(is<int P::*, int Pu::*>::v); // int P::*, int Pu::*
static_assert(!is<int Pr::*, int P::*>::v); // int Pr::*, int P::*
static_assert(is<int Pu::*, int P::*>::v); // int Pu::*, int P::*
static_assert(!is<int Vi::*, int P::*>::v); // int Vi::*, int P::*
static_assert(!up<Pr>); // up Pr
static_assert(!up<Pt>); // up Pt
static_assert(up<Pu>); // up Pu
static_assert(!up<Am>); // up Am
static_assert(up<Vi>); // up Vi
static_assert(!up<Dp>); // up Dp
