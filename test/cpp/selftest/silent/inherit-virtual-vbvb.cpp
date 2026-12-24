// cpp-inherit-virtual-1224: a58e's reading of c02d77a581 (vbvb.cpp): a virtual base's virtual base, B(7) had been dropped for B(); a newline added at the end
extern "C" int printf(const char *, ...);
struct Q { int k; Q(int k) : k(k) { printf("Q%d ", k); } Q(const Q &o) : k(o.k) { printf("Qc%d ", k); } ~Q() { printf("~Q%d ", k); } };
int ev(int x) { printf("ev%d ", x); return x; }
#define E(x) x; printf("\n");
struct B { int v; B() : v(-1) { printf("B() "); } B(int x) : v(x) { printf("B(%d) ", x); } B(int x, double y) : v(x + (int)y) { printf("B(%d,%g) ", x, y); } B(const B &o) : v(o.v) { printf("Bc%d ", v); } B(B &&o) : v(o.v) { printf("Bm%d ", v); } ~B() { printf("~B%d ", v); } };
struct V : virtual B { using B::B; int a = 1; ~V() { printf("~V "); } };
struct W : virtual V { using V::V; int b = 2; ~W() { printf("~W "); } };
struct X : virtual W { using W::W; int c = 3; };
struct Y : W { using W::W; int c = 4; };
int main() { { W w(7); printf("| %d %d %d ", w.v, w.a, w.b); } printf("\n"); { X w(8, 2.0); printf("| %d %d %d %d ", w.v, w.a, w.b, w.c); } printf("\n"); { Y w(9); printf("| %d %d %d %d ", w.v, w.a, w.b, w.c); }  printf("\n"); }
