template <class...> using vt = void; template <class T> T &&dv();
// a cast to a base, or back from it, asks for the base's access ([expr.static.cast]/2, /4, /11); a C-style cast does not ([expr.cast]/4)
template <class T, class = void> struct up { static const int v = 0; }; template <class T> struct up<T, vt<decltype(static_cast<typename T::Bs &>(dv<T &>()))>> { static const int v = 1; };
template <class T, class = void> struct upp { static const int v = 0; }; template <class T> struct upp<T, vt<decltype(static_cast<typename T::Bs *>(dv<T *>()))>> { static const int v = 1; };
template <class T, class = void> struct dn { static const int v = 0; }; template <class T> struct dn<T, vt<decltype(static_cast<T &>(dv<typename T::Bs &>()))>> { static const int v = 1; };
template <class T, class = void> struct dnp { static const int v = 0; }; template <class T> struct dnp<T, vt<decltype(static_cast<T *>(dv<typename T::Bs *>()))>> { static const int v = 1; };
template <class T, class = void> struct cc { static const int v = 0; }; template <class T> struct cc<T, vt<decltype((typename T::Bs &)(dv<T &>()))>> { static const int v = 1; };
template <class T> int f(T &t, decltype(static_cast<typename T::Bs &>(t)) *) { return 1; } template <class T> int f(T &, ...) { return 2; }
struct P { int k; }; struct S : private P { using Bs = P; int in(S &s) { return static_cast<P &>(s).k + static_cast<S &>(static_cast<P &>(s)).k; } friend int fr(S &); };
struct G : private P { using Bs = P; template <class, class> friend struct up; }; struct Q : P { using Bs = P; }; struct Z : protected P { using Bs = P; }; struct Y : Z { static P &g(Y &y) { return static_cast<P &>(y); } };
int fr(S &s) { return static_cast<P *>(&s)->k; } int c(S &s) { return ((P &)s).k + ((P *)&s)->k; }
static_assert(!up<S>::v && up<G>::v && up<Q>::v && !up<Z>::v && !upp<S>::v && !upp<G>::v && upp<Q>::v && !dn<S>::v && dn<Q>::v && !dnp<S>::v && dnp<Q>::v && cc<S>::v);
static_assert(noexcept(0)); int m(S &s, Q &q) { return f(s, 0) + f(q, 0); } template <class T> int t(T &x) { return static_cast<typename T::Bs &>(x).k; } template int t(Q &);
