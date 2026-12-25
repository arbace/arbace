template <class...> using vt = void; template <class T> T &&dv(); struct P { int k; }; struct S : private P { using Bs = P; }; struct Z : protected P {}; struct ZZ : Z {};
P &&g(S &s) { return static_cast<P &&>(s); }
// error: cannot cast to its private base class
