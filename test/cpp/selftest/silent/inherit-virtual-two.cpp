// cpp-inherit-virtual-1224: a58e's reading (two.cpp): a double diamond of virtual bases inheriting R's constructors; a newline added at the end
extern "C" int printf(const char *, ...);
struct Q { int k; Q(int k) : k(k) { printf("Q%d ", k); } Q(const Q &o) : k(o.k) { printf("Qc%d ", k); } ~Q() { printf("~Q%d ", k); } };
int ev(int x) { printf("ev%d ", x); return x; }
#define EE(x) x; printf("\n");
struct R { int r; R() : r(-1) { printf("R() "); } R(int x) : r(x) { printf("R%d ", x); } }; struct V1 : virtual R { using R::R; int a = 1; }; struct V2 : virtual V1 { using V1::V1; int b = 2; }; struct V3 : virtual V1 { using V1::V1; int c = 3; }; struct D : V2, V3 { using V2::V2; int d = 4; }; struct D2 : V2, V3 { using V2::V2; using V3::V3; };
int main() { D d(7); D2 e(8); printf("| %d %d %d %d %d %d", d.r, d.a, d.b, d.c, d.d, e.r);  printf("\n"); }
