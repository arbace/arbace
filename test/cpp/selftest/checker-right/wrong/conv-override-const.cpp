struct B { virtual operator const int *(); };
struct D : B { operator int *() override; };
int main() { }
// error: 'operator int *' marked 'override', but does not override
