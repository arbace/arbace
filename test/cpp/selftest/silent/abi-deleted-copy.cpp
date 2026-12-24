// cpp-implicit-copies-2-1224 (a58e): a class whose implicit copy is deleted, for a member's or a base's is, and whose move is trivial goes in
// registers, as clang++ 23 and g++ 15.2 pass it (.defs: clang++ -O0 -S -emit-llvm); it had gone by address
extern "C" int printf(const char *, ...);
struct Cd { int a; Cd(int x = 0) : a(x) {} Cd(const Cd &) = delete; Cd(Cd &&) = default; };
struct H6 { Cd c; int k; }; struct H7 : Cd { int k; }; struct H8 { Cd c[2]; }; struct H9 { H6 h; long l; };
extern "C" int t6(H6 h) { return h.c.a * 10 + h.k; }
extern "C" int t7(H7 h) { return h.a * 10 + h.k; }
extern "C" int t8(H8 h) { return h.c[0].a * 10 + h.c[1].a; }
extern "C" long t9(H9 h) { return h.h.k * 10 + h.l; }
extern "C" H6 m6(int x) { return H6{Cd(x), x + 1}; }
extern "C" H9 m9(int x) { return H9{{Cd(x), x + 1}, 7}; }
int main() { H8 e{}; e.c[0].a = 5; printf("%d %d %d %ld\n", t6(m6(3)), t7(H7{4, 5}), t8(static_cast<H8 &&>(e)), t9(m9(2))); }
