struct B { virtual operator int(); };
struct D : B { operator long() override; };
int main() { }
// error: 'operator long' marked 'override', but does not override
