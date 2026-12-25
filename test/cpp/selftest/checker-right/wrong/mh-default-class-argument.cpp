template <class T> struct V { int f(); }; template <class A = int> int V<A>::f() { return 1; }
int main() { }
// error: default argument for template parameter for class enclosing 'f'
