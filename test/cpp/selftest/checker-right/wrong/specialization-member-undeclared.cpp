template <class T> struct A { int k; }; template <> struct A<long> { struct C { struct D; }; }; struct A<long>::C::D { int z[5]; int f(); };
int A<long>::C::D::f() { return y[1]; }
// error: use of undeclared identifier 'y'
