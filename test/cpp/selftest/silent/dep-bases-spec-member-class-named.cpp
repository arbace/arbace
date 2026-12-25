// cpp-dep-bases-1225 (a99929's reading): a member class specialized after Q<int> was named, C by a pointer, a reference and a function's type
extern "C" int printf(const char *, ...); template <class T> struct Q { struct C { T t[4]; int g() { return 1; } }; int n; int m() { return C().g(); } };
Q<int> q; Q<int>::C *p; Q<int>::C &f(Q<int>::C); template <> struct Q<int>::C { char a; int g() { return 5; } }; int main() { Q<int>::C c; printf("%d %d %d\n", q.m(), f(c).g(), (int)sizeof c); } Q<int>::C &f(Q<int>::C c) { static Q<int>::C d; return d; }
