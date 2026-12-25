struct P { }; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Vi : virtual P {}; struct Un {}; struct Pu : P {};
P &f(Am &x) { return static_cast<P &>(x); }
// error: ambiguous conversion from derived class
