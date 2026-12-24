struct P { int a; }; enum class S { a }; int q(const P &); template <class T> auto bd(T t) { return q({t}); }
template <class T> concept C = requires(T t) { bd(t); };
int main() { return C<S>; }
// error: a scoped enumeration
