template <class T> struct V { template <class X> int g(); }; template <class A> template <class X = long> int V<A>::g() { return sizeof(X); }
int main() { return V<int>().g<char>(); }
