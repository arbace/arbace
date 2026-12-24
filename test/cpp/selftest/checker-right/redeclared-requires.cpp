template <class T> int h(T t) requires(sizeof(t) > 4); template <class Q> int h(Q q) requires(sizeof(q) > 4) { return 1; } int g() { return h(1L); }
int main() { }
