template <auto M> int v = 0; template <class T, T *P> int v<P> = 1; template <class C, class T, T C::*P> int v<P> = 2; struct S { int k; }; int g; int main() { return v<&S::k> + v<&g> + v<3> - 3; }
