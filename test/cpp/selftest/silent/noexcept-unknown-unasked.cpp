// cpp-vector-order-1225: a noexcept-specifier nobody asks, of an overload not chosen and of a member never called, refuses no program
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept;
template <class C> auto first(C &c) noexcept(noexcept(c.begin())) -> decltype(c.begin()) { return c.begin(); }
template <class T, unsigned long N> T *first(T (&a)[N]) noexcept { return a; }
template <class T> struct Box { T t; void swap(Box &o) noexcept(noexcept(t.swap(o.t))) { t.swap(o.t); } int get() const noexcept { return t; } };
struct V { int k; int *begin() noexcept { return &k; } }; struct W { int k; int *begin() { return &k; } };
int main() { int a[] = {5, 3}; V v{7}; W w{8}; Box<int> b{4}; printf("%d%d %d%d %d%d %d%d\n", *first(a), noexcept(first(a)), *first(v), noexcept(first(v)), *first(w), noexcept(first(w)), b.get(), noexcept(b.get())); }
