template <class...> using vt = void; template <class T> T &&dv(); struct P { int k; }; struct S : private P { using Bs = P; }; struct Z : protected P {}; struct ZZ : Z {};
S &g(P &p) { return static_cast<S &>(p); }
// error: cannot cast to its private base class
