// cpp-vector-order-1225: a noexcept-specifier is manifestly constant-evaluated, a null pointer among its values: <compare>'s _Synth3way, whose
// noexcept had been false for every type
extern "C" int printf(const char *, ...);
template <class T, class U> constexpr bool nx(const T *t = nullptr, const U *u = nullptr) { return noexcept(*t < *u) && noexcept(*u < *t); }
struct Q { int k; bool operator<(const Q &) const; }; struct N { int k; bool operator<(const N &) const noexcept; };
struct S { template <class T, class U> static constexpr bool m(const T *t = nullptr, const U *u = nullptr) { if (t == nullptr) return noexcept(*t < *u); return false; }
template <class T, class U> bool operator()(const T &t, const U &u) const noexcept(m<T, U>()) { return t < u; } };
template <class T> void f(T) noexcept(nx<T, T>()) {} void g() noexcept(nx<int, int>(0, 0)) {}
int main() { S s; int i = 1; Q *q = nullptr; N *n = nullptr; printf("%d%d%d %d%d%d %d\n", noexcept(f(i)), noexcept(f(*q)), noexcept(f(*n)), noexcept(s(i, i)), noexcept(s(*q, *q)), noexcept(s(*n, *n)), noexcept(g())); }
