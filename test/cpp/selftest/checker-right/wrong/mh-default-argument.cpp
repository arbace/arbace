template <class T> struct V { int f(int); }; template <class A> int V<A>::f(int x = 2) { return x; }
int main() { }
// error: redeclaration of 'f' may not have default arguments
