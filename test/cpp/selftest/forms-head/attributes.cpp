// std: gnu++20
// queue 872: every attribute that means more than a warning is in the form or its declaration is text: on declarations, declarators,
// parameters, types, classes, enumerations, enumerators, namespaces, labels, statements
// text: {:attribute 9, :attr 3, :overlap 2, :BuiltinExpr 1}
int a1 __attribute__((section(".data.a1"))) = 1, *b1 __attribute__((aligned(64))) = &a1;
int __attribute__((weak)) c1 = 1;
[[gnu::aligned(64)]] int d1 = 1;
int *[[foo::bar]] e1 = &d1;
__attribute__((noinline, noclone)) static int f1(int x) { return x; }
[[gnu::noinline, gnu::cold]] int f2(int x) { return x; }
[[using gnu: noinline, used]] int f3() { return 0; }
int f4(const char *s) __attribute__((nonnull(1), pure));
int f4(const char *s) { return s[0] - 'a'; }
struct C { operator int() const __attribute__((noinline)); static int s() __attribute__((cold)); };
C::operator int() const { return 0; }
int C::s() { return 0; }
[[noreturn]] void f6();
void f6() { for (;;); }
int (*f7)(const char *) __attribute__((section(".data.f7"))) = f4;
extern "C" __attribute__((visibility("hidden"))) int f8() { return 0; }
template <class T> [[gnu::noinline]] T f9(T t) { return t; }
struct __attribute__((packed)) P1 { char c; int i; };
struct P2 { char c; int i; } __attribute__((packed));
struct [[gnu::packed]] P3 { char c; int i; } p3;
struct P4 { char c; int i __attribute__((packed)); [[gnu::aligned(16)]] int j; __attribute__((noinline)) int m() { return 0; } };
template <class T> struct [[gnu::packed]] P5 { char c; T t; };
template <> struct [[gnu::packed]] P5<long> { char c; long t; };
enum __attribute__((packed)) E1 { e11, e12 };
enum E2 { e21, e22 } __attribute__((packed));
enum class __attribute__((packed)) E3 { e31 };
typedef int T1 __attribute__((aligned(32)));
using T2 [[gnu::aligned(32)]] = int;
using T3 = int __attribute__((aligned(32)));
typedef int T4 __attribute__((vector_size(16)));
inline namespace v1 __attribute__((abi_tag("v1"))) { int n1 = 0; }
namespace n2 __attribute__((visibility("hidden"))) { int n3 = 0; }
int st(int n)
{
    goto L;
L: __attribute__((cold));
    if (n) [[unlikely]]
        n = 0;
    else [[likely]]
        n++;
    auto l = [](int x) __attribute__((noinline)) { return x; };
    for (int i [[gnu::aligned(16)]] = 0; i < 1; i++)
        n -= 1;
    return l(n);
}
int main()
{
    T4 v = {0, 0, 0, 0};
    return a1 - *b1 + c1 - *e1 + f1(0) + f2(0) + f3() + f4("a") + C() + C::s() + f7("a") + f8() + f9(0) + (sizeof(P1) != 5) + (sizeof(P2) != 5)
         + (sizeof(p3) != 5) + (alignof(P4) != 16) + (__builtin_offsetof(P4, i) != 1) + P4().m() + (sizeof(P5<int>) != 5) + (sizeof(P5<long>) != 1 + sizeof(long))
         + (sizeof(E1) != 1) + (sizeof(E2) != 1) + (alignof(T1) != 32) + (alignof(T2) != 32) + (alignof(T3) != 32)
         + v[1] + n1 + n2::n3 + st(0);
}
