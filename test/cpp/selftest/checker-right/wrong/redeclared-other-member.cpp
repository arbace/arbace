template <class T> auto g(T t) -> decltype(t.v); template <class Q> auto g(Q q) -> decltype(q.w) { return q.w; } struct V { int v, w; }; int main() { return g(V{9, 1}); } // error: ambiguous
