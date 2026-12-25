struct B { virtual int f() &; };
struct D : B { int f() && override; };
int main() { }
// error: 'f' marked 'override', but does not override
