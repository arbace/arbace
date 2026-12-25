// cpp-assign-value-1225: `&C::operator T` is a pointer to member function; it was typed as a pointer to function, and refused
extern "C" int printf(const char *, ...);
struct B { int k = 4; operator int() { return k; } operator long() const & { return 6; } virtual operator bool() { return true; } int m() { return 7; } };
struct D : B { operator bool() override { return false; } };
template <class T> int kind(T) { return 0; } template <class R, class C> int kind(R (C::*)()) { return 1; } template <class R, class C> int kind(R (C::*)() const &) { return 2; }
template <class C, class R> R call(C &c, R (C::*p)()) { return (c.*p)(); }
int main() { B b; int (B::*p)() = &B::operator int; auto q = &B::operator int; auto r = &B::operator long; bool (B::*v)() = &B::operator bool; D d; B &e = d; printf("%d %d %ld %d%d %d\n", (b.*p)(), (b.*q)(), (b.*r)(), (b.*v)(), (e.*v)(), call(b, &B::operator int)); printf("%d%d%d%d\n", kind(&B::operator int), kind(&B::operator long), kind(&B::operator bool), kind(&B::m)); }
