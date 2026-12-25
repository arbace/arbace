template <class T> struct V { template <class X> int g(); }; template <class A> template <class X = long> int V<A>::g() { return sizeof(X); }
int main() { }
// error: default argument for template parameter for class enclosing 'g'
