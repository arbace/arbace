struct P { }; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Vi : virtual P {}; struct Un {}; struct Pu : P {};
Vi &f(P &x) { return static_cast<Vi &>(x); }
// error: via virtual base
