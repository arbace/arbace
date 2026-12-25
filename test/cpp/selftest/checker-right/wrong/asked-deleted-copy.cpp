struct A { A() = default; A(const A &) = delete; }; struct B { A a; }; static_assert(!__is_constructible(B, const B &)); int main() { B b; B c(b); }
// error: 144: call to deleted function
