extern "C" int printf(const char *, ...);
// cpp-hidden-friend-1225: declared before the class, the friend is the namespace's own; two classes' friends; an operator; one named by its template-id
namespace n { struct A; int f(A, long); template <class T> int t(T, long); struct A { int v = 1; friend int f(A a, long) { return a.v + 20; } template <class T> friend int t(T a, long) { return a.v + 21; } friend int operator+(A a, long) { return a.v + 22; }
  template <class T> friend T s(A) { return T(23); } friend int w(A, int); friend int w(A, long) { return 25; } }; int w(A, int) { return 14; } struct Z { friend int w(Z, long) { return 26; } friend int w(A, Z) { return 27; } }; }
int main() { n::A a; n::Z z; printf("%d %d %d %d %d\n", n::f(a, 1), n::t(a, 1), a + 1L, s<int>(a), n::w(a, 1L)); printf("%d %d %d\n", w(a, 1L), w(z, 1L), w(a, z)); }
