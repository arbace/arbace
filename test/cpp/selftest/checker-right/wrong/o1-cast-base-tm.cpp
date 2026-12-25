template <class...> using vt = void; template <class T> T &&dv(); struct P { int k; }; struct S : private P { using Bs = P; }; struct Z : protected P {}; struct ZZ : Z {};
template <class T> int t(T &x) { return static_cast<typename T::Bs &>(x).k; } int g(S &s) { return t(s); }
// error: cannot cast to its private base class
