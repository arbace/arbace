// cpp-owed-3-1225: a static_cast to an aggregate whose base is ambiguous in the operand
struct P { int i; }; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Hold { P p; };
void f(Am &a) { static_cast<Pu>(a); }
int main() { }
// error: ambiguous conversion from derived class
