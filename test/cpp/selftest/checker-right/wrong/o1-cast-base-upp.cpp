template <class...> using vt = void; template <class T> T &&dv(); struct P { int k; }; struct S : private P { using Bs = P; }; struct Z : protected P {}; struct ZZ : Z {};
int g(S &s) { return static_cast<P *>(&s)->k; }
// error: cannot cast to its private base class
