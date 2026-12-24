struct A { A() = default; A(const A &) = delete; }; struct B { A a; }; template <class T> requires requires(T &t) { T(t); } int f() { return 1; } int main() { return f<B>(); }
// error: no matching function for call
