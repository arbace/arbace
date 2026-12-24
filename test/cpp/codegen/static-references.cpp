// cpp-loud-1224: a reference bound to a static object, a part of one or a function is initialized before the program starts ([basic.start.static]/2,
// [expr.const]/4), so an earlier variable's initializer reads through it; `extern "C" int x;` is a declaration ([dcl.link]/7)
extern "C" int printf(const char *, ...);
struct S { int z; int a[3]; }; struct B { int b; }; struct D : S, B { int d; }; int one() { return 1; } int f(int x) { return x + 1; }
extern int &r1; extern int &r2; extern int &r3; extern int &r4; extern B &r5; extern int (&r6)(int); extern const int &r8; extern int &r9; extern S &r10; extern int (&r11)[3]; extern int *p1; template <class T> struct W { static T &w; }; extern int g[3]; extern S s; extern D d; int gi = 3; int *gp = &gi;
int e1 = r1, e2 = r2, e3 = r3, e4 = r4, e5 = r5.b, e6 = r6(1), e10 = r10.z, e11 = r11[2], e12 = W<int>::w, e13 = *p1;
int &r1 = gi; int &r2 = g[1]; int &r3 = s.a[2]; int &r4 = r3; B &r5 = d; int (&r6)(int) = f; int &r9 = *gp; S &r10 = d; int (&r11)[3] = s.a; int *p1 = &r2; template <class T> T &W<T>::w = gi; int &r12 = g[one()]; inline int &r13 = gi; static int &r14 = g[2]; extern "C" int &r15; int &r15 = r1; namespace { int &r16 = r14; } const int &r17 = gi; volatile int &r18 = gi; int k = 4; int &r19 = (0, k); int &r20 = true ? k : gi; int &r21 = (int &)k;
int g[3] = {1, 2, 3}; S s = {4, {5, 6, 7}}; D d = {{8, {9, 10, 11}}, {12}, 13};
extern int late; int *pl = &late; int late = 51; extern "C" int lnk; int lnk = 52;
int main() {
  printf("%d %d %d %d %d %d %d %d %d %d\n", e1, e2, e3, e4, e5, e6, e10, e11, e12, e13);
  printf("%d %d %d %d %d %d %d %d %d %d %d\n", r9, r12, r13, r14, r15, r16, r17, r18, r19, r20, r21); printf("%d %d\n", *pl, lnk); r1 = 30; r14 = 31; printf("%d %d %d %d\n", gi, r16, r17, W<int>::w);
}
