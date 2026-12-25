// cpp-owed-3-1225: a returned object's base, ambiguous
struct P { int i; }; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Hold { P p; };
P f(Am &a) { return a; }
int main() { }
// error: ambiguous conversion from derived class
