template <class T> struct V { template <class X> struct M; }; template <class A = int> template <class X> struct V<A>::M {};
int main() { }
// error: default argument for template parameter for class enclosing
