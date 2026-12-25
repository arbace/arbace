// cpp-implicit-three-1225: `throw h;` where the standards differ: C++17 takes no parameter and no reference, and the constructor it chooses must take an rvalue reference to the class; g++ keeps that last in C++20
extern "C" int printf(const char *, ...); extern "C" [[noreturn]] void exit(int);
void next();
int in = 0;
struct Say { Say(const char *s) { if (in) { in = 0; printf("%s\n", s); next(); } } };
struct H { H() {} H(const H &) { Say("copy"); } H(H &&) { Say("move"); } };
struct L { L() {} L(L &) { Say("L &"); } L(const L &) { Say("const L &"); } };
struct Tb { Tb() {} Tb(const Tb &) { Say("Tb copy"); } template <class T> Tb(const T &&) { Say("template const &&"); } };
struct Cr { Cr() {} Cr(const Cr &) { Say("Cr copy"); } Cr(const Cr &&) { Say("const &&"); } };
void c1() { L h; in = 1; throw h; }
void c2() { H a; H &&h = static_cast<H &&>(a); in = 1; throw h; }
void c3p(H h) { in = 1; throw h; }
void c3() { c3p(H()); }
void c4() { const Cr h; in = 1; throw h; }
void c5p(L h) { in = 1; throw h; }
void c5() { c5p(L()); }
void c6() { Tb h; in = 1; throw h; }
void (*cs[])() = {c1, c2, c3, c4, c5, c6};
unsigned at = 0;
void next() { if (at == sizeof cs / sizeof *cs) exit(0); unsigned i = at++; printf("%u ", i + 1); cs[i](); }
int main() { next(); }
