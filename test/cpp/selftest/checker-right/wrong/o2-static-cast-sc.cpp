struct P { }; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Vi : virtual P {}; struct Un {}; struct Pu : P {};
int &f(long &x) { return static_cast<int &>(x); }
// error: invalid cast
