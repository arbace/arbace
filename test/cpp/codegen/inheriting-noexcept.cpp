// cpp-loud-1224: an inheriting constructor is noexcept when the constructor it calls and the default initializations of the other bases and
// members are ([except.spec]/8): one with a member whose constructor throws ended the program
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
struct B { B(int) noexcept {} B(long) {} };
struct M { M() noexcept(false) {} }; struct Thr { Thr() { throw 4; } };
struct D : B { using B::B; }; struct E : B { using B::B; M m; }; struct F : B { using B::B; int k = 1; };
struct V : virtual B { using B::B; }; struct W : V { using V::V; W() : B(1), V(1) {} };
struct G : B { using B::B; Thr m; }; struct H : G { using G::G; };
int main() {
  P(noexcept(D(1)), noexcept(D(1L)), noexcept(E(1)), noexcept(F(1)));
  P(noexcept(F(1L)), noexcept(V(1)), noexcept(V(1L)), noexcept(D(D(1))));
  P(__is_nothrow_constructible(E, int), __is_nothrow_constructible(F, int), __is_nothrow_constructible(G, int), __is_nothrow_constructible(H, int));
  try { G g(1); } catch (int i) { printf("caught %d\n", i); }
  try { H h(1); } catch (int i) { printf("caught %d\n", i); }
}
