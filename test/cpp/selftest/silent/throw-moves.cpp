// cpp-implicit-three-1225: the exception object of `throw h;`, h moved where it is implicitly movable ([class.copy.elision]/3; an xvalue in C++23,
// [expr.prim.id.unqual]/4) and its scope does not extend beyond the innermost enclosing try block. Each constructor of the exception object starts the next case.
extern "C" int printf(const char *, ...); extern "C" [[noreturn]] void exit(int);
void next();
int in = 0; // a throw's operand is being copied: the constructor that runs is the exception object's
struct Say { Say(const char *s) { if (in) { in = 0; printf("%s\n", s); next(); } } };
struct H { int k = 1; H() {} H(int k) : k(k) {} H(const H &) { Say("copy"); } H(H &&) { Say("move"); } H(const volatile H &) { Say("volatile copy"); } };
struct L { L() {} L(L &) { Say("L &"); } L(const L &) { Say("const L &"); } };
struct Mo { Mo() {} Mo(Mo &&) { Say("only move"); } };
template <class T> struct Lv { enum { v = 0 }; }; template <class T> struct Lv<T &> { enum { v = 1 }; };
struct Tm { Tm() {} Tm(const Tm &) { Say("Tm copy"); } template <class T> Tm(T &&) { Say(Lv<T>::v ? "template &" : "template &&"); } };
struct Vm { Vm() {} Vm(const Vm &) { Say("Vm copy"); } Vm(Vm &&) { Say("Vm move"); } virtual ~Vm() {} };
struct Dv : Vm { int j = 2; };
H gh; int zero;
void c1() { try { H h; in = 1; throw h; } catch (...) {} }
void c2() { H h; try { in = 1; throw h; } catch (...) {} }
void c3() { H h; in = 1; throw h; }
void c4() { try { volatile H h; in = 1; throw h; } catch (...) {} }
void c5() { try { H &h = gh; in = 1; throw h; } catch (...) {} }
void c6p(H h) { in = 1; throw h; }
void c6() { c6p(H(3)); }
void c7p(H h) { try { in = 1; throw h; } catch (...) {} }
void c7() { c7p(H(3)); }
void c8p(H h) try { in = 1; throw h; } catch (...) {}
void c8() { c8p(H(3)); }
void c9() { H h; [h]() mutable { in = 1; throw h; }(); }
void c10() { H h; [&h] { in = 1; throw h; }(); }
void c11() { [h = H(4)]() mutable { in = 1; throw h; }(); }
void c12() { [] { H h; in = 1; throw h; }(); }
void c13() { try { H h; { in = 1; throw h; } } catch (...) {} }
void c14() { static H h; in = 1; throw h; }
void c15() { H h, g; in = 1; throw zero ? h : g; }
void c16() { const H h; in = 1; throw h; }
void c17() { Mo h; in = 1; throw h; }
template <class T> void c18t(T h) { T g; if (zero) throw h; in = 1; throw g; }
void c18() { c18t<Mo>(Mo()); }
void c19() { Tm h; in = 1; throw h; }
void c20() { Dv h; in = 1; throw h; }
void c21() { thread_local H h; in = 1; throw h; }
void c22() { H h; try { try { zero = 0; } catch (...) {} in = 1; throw h; } catch (...) {} }
void c23() { try { zero = 0; } catch (H h) { throw h; } H h; in = 1; throw h; }
void c24() { try { H a[2]; in = 1; throw a[1]; } catch (...) {} }
void c25() { struct P { H a; } p; in = 1; throw p.a; }
void c26() { H h; auto &&r = [&] { try { H g; in = 1; throw g; } catch (...) {} }; r(); }
void c27() { H h; zero ? 0 : (in = 1, throw h, 0); }
void c28() { try { if (H h; !zero) { in = 1; throw h; } } catch (...) {} }
void c29() { for (H h;;) try { H g; in = 1; throw g; } catch (...) {} }
void c30() { try { [](H h) { in = 1; throw h; }(H(5)); } catch (...) {} }
void c31() { try { struct S { static void f(H h) { in = 1; throw h; } }; S::f(H(6)); } catch (...) {} }
void c32() { try { H h; try { zero = 0; } catch (...) { in = 1; throw h; } in = 1; throw h; } catch (...) {} }
H back() { volatile H h; in = 1; return h; }
void c33() { back(); }
void (*cs[])() = {c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, c12, c13, c14, c15, c16, c17, c18, c19, c20, c21, c22, c23, c24, c25, c26, c27, c28, c29,
 c30, c31, c32, c33
};
unsigned at = 0;
void next() { if (at == sizeof cs / sizeof *cs) exit(0); unsigned i = at++; printf("%u ", i + 1); cs[i](); }
int main() { next(); }
