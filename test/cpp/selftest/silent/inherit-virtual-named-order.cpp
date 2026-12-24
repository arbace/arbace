// cpp-inherit-virtual-1224: a58e's second reading of 41f4b08e29 (p6.cpp): W before Q, and through T : Q, held before, kept; <cstdio> for extern "C" printf
extern "C" int printf(const char *, ...);
struct B{int b;B():b(-1){printf("B()\n");}B(int x):b(x){printf("B(%d)\n",x);}};
struct W:virtual B{using B::B;int w=1;W(){printf("W()\n");}}; struct Q:virtual B{int q=3;Q(){printf("Q()\n");}};
struct R:W,Q{using W::W;}; struct T:Q{int t=4;}; struct U:T,W{using W::W;};
int main(){R r(5);printf("r %d %d %d\n",r.b,r.q,r.w);U u(6);printf("u %d %d %d %d\n",u.b,u.q,u.w,u.t);}
