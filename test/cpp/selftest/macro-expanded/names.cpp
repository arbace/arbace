// std: gnu++20
// after-tag 231 (871's data/871/macro-names.cpp): a name inside a macro's argument keeps its qualifier and its template arguments in the
// form, as outside a macro; main returns 0
#define E(X) X
#define QG q::g
#define IN(N, x) N::x
int g = 2;
namespace q { int g = 1; int f(long) { return 1; } }
int f(int) { return 2; }
struct A { static int s; static int k() { return 1; } int v() { return 1; } };
int A::s = 1;
int s = 2;
int k() { return 2; }
template <typename T> int z() { return sizeof(T); }
template <typename T = char> int y() { return sizeof(T); }
template <typename T> constexpr const int vt = sizeof(T);
enum class C : int { c = 1 };
int c = 2;
struct B : A { int v() { return 2; } };
int main()
{
    B b;
    int (A::*pm)() = E(&A::v);
    int r = (E(q::g) != 1) + 2 * (E(q::f(1)) != 1) + 4 * (E(A::s) != 1) + 8 * (E(y<int>()) != 4) + 16 * (E((int)C::c) != 1);
    r = r + 32 * (E(b.A::v()) != 1) + 64 * (E(::g) != 2) + 128 * (E(vt<int>) != 4) + 256 * (QG != 1) + 512 * (IN(q, g) != 1);
    return r + 1024 * (E(E(z<long>())) != sizeof(long)) + 2048 * (E(A::k()) != 1) + 4096 * ((b.*pm)() != 1);
}
