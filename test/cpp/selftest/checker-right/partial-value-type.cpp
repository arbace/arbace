template<auto V> struct mo; template<class C, class T, T C::*M> struct mo<M> { static const int k = 0; }; struct K { int c; }; int main() { return mo<&K::c>::k; }
