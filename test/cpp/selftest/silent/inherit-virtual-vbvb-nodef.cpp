// cpp-inherit-virtual-1224: a58e's reading (vbvb_nodef.cpp): B without a default constructor; Y's line is g++ 15.2's (clang++ 23 refuses it:
// "constructor inherited by 'Y' from base class 'B' is implicitly deleted"); a newline added at the end
extern "C" int printf(const char *, ...);
struct Q { int k; Q(int k) : k(k) { printf("Q%d ", k); } Q(const Q &o) : k(o.k) { printf("Qc%d ", k); } ~Q() { printf("~Q%d ", k); } };
int ev(int x) { printf("ev%d ", x); return x; }
#define E(x) x; printf("\n");
struct B { int v; B(int x) : v(x) { printf("B(%d) ", x); } };
struct V : virtual B { using B::B; int a = 1; };
struct W : virtual V { using V::V; int b = 2; };
struct Y : W { using W::W; };
int main() { V v(6); W w(7); Y y(8); printf("| %d %d %d", v.v, w.v, y.v);  printf("\n"); }
