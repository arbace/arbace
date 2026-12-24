// cpp-inherit-virtual-1224: a58e's second reading of 41f4b08e29 (p1.cpp): the base the using-declaration names inherits, W, and not the first base over B, Q, whose Q() had never run; <cstdio> for extern "C" printf
extern "C" int printf(const char *, ...);
struct B{int b;B():b(-1){printf("B()\n");}B(int x):b(x){printf("B(%d)\n",x);}};
struct W:virtual B{using B::B;};
struct Q:virtual B{int q=3;Q(){printf("Q()\n");}};
struct R:Q,W{using W::W;};
int main(){R r(5);printf("r %d %d\n",r.b,r.q);}
