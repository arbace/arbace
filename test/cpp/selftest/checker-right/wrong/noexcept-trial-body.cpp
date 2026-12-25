// cpp-concepts-back-1225: a function's body first analyzed in a trial reading reports its errors
template <class T> auto h(T t) { return t.nope; }
struct Q { template <class A> void m(A) noexcept(noexcept(h(A()))); } q; int main() { q.m(1); }
// error: is not a structure or union
