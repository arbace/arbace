template <class T> struct V { int f(int = 1); }; template <class A> int V<A>::f(int x = 2) { return x; }
int main() { return V<int>().f(); }
