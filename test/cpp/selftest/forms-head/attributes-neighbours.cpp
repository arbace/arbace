// std: gnu++20
// queue 872: an attribute that begins what follows is not the one before it (an access specifier, a body, a `;`)
// text: {:attribute 1, :FileScopeAsmDecl 1}
struct A { public: __attribute__((noinline)) virtual int f() { return 1; } protected:
  __attribute__((cold)) int g(); ; __attribute__((hot)) int h(); private: [[gnu::cold]] int i(); };
template <class T> void t(T) { }
__attribute__((noinline)) int u1();
struct B { friend void fr(B) { } __attribute__((noinline)) int v(); template <class T> void w(T) { } __attribute__((cold)) int y(); B() { } __attribute__((cold)) ~B(); enum E { e } __attribute__((packed)); enum F { f2 }; __attribute__((cold)) void z(); using T = int; __attribute__((cold)) void z2(); };
int f() { return 0; }
__attribute__((noinline)) int u2();
extern "C" { } __attribute__((noinline)) int u3();
extern "C" void c() { }
__attribute__((noinline)) int u4();
namespace n { } __attribute__((noinline)) int u5();
asm("nop"); __attribute__((noinline)) int u6();
int bl() { if (f()) { } __attribute__((unused)) int q = 1; { } __attribute__((aligned(16))) int r = q; ; __attribute__((aligned(16))) int s = r; switch (s) { case 1: __attribute__((fallthrough)); case 2: ; } return s; }
template <> void t<int>(int) { }
__attribute__((noinline)) int u7();
int main() { return bl() - 1; }
