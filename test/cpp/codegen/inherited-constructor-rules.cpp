// cpp-loud-1224: an inherited constructor is deleted where another base or a member has no default constructor ([class.inhctor.init]/1 with
// [class.default.ctor]/2), and hidden by one of the same parameters of each class on its way ([namespace.udecl]/14)
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace gone {
struct B { B(int) {} }; struct N { N(int) {} }; struct D : B { using B::B; N n; }; struct E : B, N { using B::B; }; struct F : B { using B::B; N n = 3; }; struct G { G(int) {} ~G() = delete; }; template <class T> concept I = requires { T(1); }; template <class T, class A> concept C = __is_constructible(T, A);
void run() { P(I<D>, I<E>, I<F>, C<D, int>); P(C<E, int>, C<F, int>, C<B, long>, 0); }
}
namespace hid {
struct B { int v; B(int x) : v(x) {} B(char) : v(100) {} }; struct D : B { using B::B; D(int x) : B(x + 50) {} }; struct E : D { using D::D; E(char) : D(7) { v++; } }; struct V { int k; V(int x) : k(x) {} }; struct A : virtual V { using V::V; A(int x) : V(x + 1) {} }; struct C : A { using A::A; C(long x) : V((int)x), A(2) {} };
void run() { P(D(1).v, D((char)1).v, E(1).v, E((char)1).v); P(A(1).k, C(4L).k, 0, 0); }
}
int main() { gone::run(); hid::run(); }
