struct ND { int v; ~ND() = delete; }; struct HN { ND n; }; template <class A> constexpr bool q = requires(A &a) { A(a); }; int f() { return q<HN>; }
int main() { }
