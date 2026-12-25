template <class T> struct V { int f(int x) { return x; } }; template <> int V<int>::f(int x = 2) { return x; }
int main() { return V<int>().f(1); }
