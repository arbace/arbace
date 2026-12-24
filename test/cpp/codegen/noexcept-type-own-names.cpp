// an entity's own noexcept is never in its own mangled name (the Itanium C++ ABI's <encoding>): a plain, a member, a static
// member, a template's specialization, a virtual function and its thunk, a local static's prefix; `Do` only where the
// function type is a parameter, a template argument or a pointee. As g++ 15.2's symbols; prints 3 4 5 6 7 8
#include <cstdio>
void f() noexcept {}
struct S { void m() noexcept {} static void sm() noexcept {} };
template <class T> T tf(T x) noexcept { return x; }
struct A { virtual int v() noexcept { return 1; } virtual ~A() {} };
struct B { virtual int w() { return 2; } virtual ~B() {} };
struct C : B, A { int v() noexcept override { return 6; } };
int counter() noexcept { static int n = 7; return n++; }
void take(void (*)() noexcept) {}
template <class F> void targ(F) {}
int main() {
  f(); S s; s.m(); S::sm(); take(f); targ(&S::sm);
  C c; A *a = &c;
  int c1 = counter(); int c2 = counter();
  std::printf("%d %d %d %d %d %d\n", tf(3), tf(4L) == 4 ? 4 : 0, 5, a->v(), c1, c2);
}
