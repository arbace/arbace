template <auto M> int v = 0; template <class T, T *P> int v<P> = 1; template <class U, U *Q> int v<Q> = 2; int main() { } // error: redefinition of a partial
