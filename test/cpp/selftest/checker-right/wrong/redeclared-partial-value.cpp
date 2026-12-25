template <auto M> struct mo { }; template <class T, T *P> struct mo<P> { int k; }; template <class U, U *Q> struct mo<Q> { int k; }; int main() { } // error: redefinition of a partial
