// cpp-concepts-back-1225 (review): a noexcept-specifier that nobody needs, [except.spec]/13, of a losing candidate, a virtual or unused member, is no error
struct E { int k; }; template <class A> auto h(A a) { return a.nope; }
struct M { template <class A> void m(A) noexcept(noexcept(h(A()))); void m(E); M(int); template <class T> M(T) noexcept(noexcept(h(T()))); };
template <class A> void f(A, ...) noexcept(noexcept(h(A()))); template <class A> int f(A, int); template <class T> concept C = requires(T t) { f(t, 1); };
template <class T> struct V { virtual void m() noexcept(noexcept(h(T()))) { } }; template <class T> int g(V<T> *) { return 1; }
template <class T> struct U { U(); U(int) noexcept(noexcept(h(T()))); ~U(); void m() noexcept(noexcept(h(T()))) { } void n(); T t; };
int k(E e) { M m(1); m.m(e); U<E> u; u.n(); return f(e, 1) + noexcept(f(e, 1)) + C<E> + g<E>(nullptr); }
int main() { }
