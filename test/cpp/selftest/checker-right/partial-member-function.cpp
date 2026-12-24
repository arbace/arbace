struct K { int c() const { return 1; } }; template <auto M> struct C5 { }; template <class R, class C, R (C::*M)() const> struct C5<M> { static constexpr int k = 1; }; int f() { return C5<&K::c>::k; }
int main() { }
