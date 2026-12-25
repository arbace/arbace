template <class T, class U> struct A { template <class P> struct B { int x; }; }; template <class T> struct A<T, int> { template <class P> struct B { int x[2]; }; };
template <class T> template <class P> struct A<T, int>::B<P *> { T c[3]; }; template <class T> template <class P> struct A<T, int>::B<P *> { T c[5]; };
// error: redefinition of 'struct B<P*>'
