template <class T> struct B { template <class U> void g(U); }; template <class A> template <class T> void B<A>::g(T) { }
