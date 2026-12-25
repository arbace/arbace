int main() { struct B { virtual int h() { return 0; } }; struct D : B { long h() { return 0; } } d; return (int)d.h(); }
