struct B { virtual operator int(); };
struct D : B { operator int() const override; };
int main() { }
// error: 'operator int' marked 'override', but does not override
