// cpp-owed-3-1225: a member of an aggregate, in parentheses, from a class with two such bases
struct P { int i; }; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Hold { P p; };
void f(Am &a) { Hold h(a); }
int main() { }
// error: ambiguous conversion from derived class
