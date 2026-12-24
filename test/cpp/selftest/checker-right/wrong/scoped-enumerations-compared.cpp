enum class A { a }; enum class B { b }; template <class T, class U> bool f(T t, U u) { return t < u; }
int main() { return f(A::a, B::b); }
// error: no match for 'operator<'
