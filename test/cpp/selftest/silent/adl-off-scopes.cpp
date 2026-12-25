// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: a block's declaration, one of an enclosing block, a parameter's or a variable's name; a block's using-declaration leaves it on. clang++'s output: g++ 15.2 answers 1 for both(), a block's using-declaration beside a declaration, where /3 has no lookup
extern "C" int printf(const char *, ...);
namespace N { struct S {}; int f(S) { return 1; } int f2(S) { return 1; } }
int f(...) { return 2; } struct F { int operator()(N::S) const { return 3; } }; int f2(...) { return 2; }
int par(int (*f)(...), N::S s) { return f(s); } int obj(F f, N::S s) { return f(s); }
int blk(N::S s) { using ::f; return f(s); } int var(N::S s) { F f; return f(s); } int nest(N::S s) { int f2(...); { return f2(s); } } int lam(N::S s) { int f2(...); return [&] { return f2(s); }(); }
int after(N::S s) { int r = f2(s); int f2(...); return r * 10 + f2(s); } int both(N::S s) { using ::f2; int f2(...); return f2(s); }
template <class T> int tp(T s) { int f2(...); { return f2(s); } }
int main() { N::S s; printf("%d %d %d %d %d %d %d %d %d\n", par(f, s), obj({}, s), blk(s), var(s), nest(s), lam(s), after(s), both(s), tp(s)); }
