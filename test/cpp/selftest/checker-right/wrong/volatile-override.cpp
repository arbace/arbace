struct B { virtual int f() volatile; }; struct D : B { int f() override { return 2; } }; int main() { } // error: does not override
