// cpp-owed-3-1225: a copy of a base that is ambiguous, [class.member.lookup], [over.best.ics]
struct P { int i; }; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Hold { P p; };
void f(Am &a) { P p = a; }
int main() { }
// error: ambiguous conversion from derived class
