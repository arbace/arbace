// cpp-owed-3-1225: the first element of an aggregate, its base, from a class with two of them
struct P { int i; }; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Hold { P p; };
void f(Am &a) { Pu p{a}; }
int main() { }
// error: ambiguous conversion from derived class
