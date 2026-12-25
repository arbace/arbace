template <class T> struct A { int f() { auto l = [](int T) { return T; }; return l(0); } }; int main() { return A<int>().f(); }
