template <class T> struct B { struct I { void f(int); typedef int K; }; typedef int K; }; template <class K> void B<K>::I::f(int K) { }
