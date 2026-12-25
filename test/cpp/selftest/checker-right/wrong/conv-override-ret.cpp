struct B { virtual operator B *(); };
struct D : B { operator D *() override; };
int main() { }
// error: 'operator D *' marked 'override', but does not override
