struct P { }; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Vi : virtual P {}; struct Un {}; struct Pu : P {};
Pu &f(Pu (*g)()) { return static_cast<Pu &>(g()); }
// error: invalid cast
