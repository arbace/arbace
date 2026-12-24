template <class T> int h(T t) requires(sizeof(t) > 4); template <class Q> int h(Q q) requires(sizeof(q) > 5) { return 1; } int main() { return h(1L); } // error: ambiguous
