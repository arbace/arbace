template <class T> auto g(T t) -> decltype(t.v); template <class Q> auto g(Q q) -> decltype(q.v) { return q.v; } struct V { int v; }; int f() { return g(V{9}); }
int main() { }
