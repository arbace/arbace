// cpp-inherit-virtual-1224: a58e's second reading of 41f4b08e29 (p5.cpp): the same without virtual, older than the branch (r -1 5 3 for r 5 -1 3); <cstdio> for extern "C" printf
extern "C" int printf(const char *, ...);
struct B{int b;B():b(-1){printf("B()\n");}B(int x):b(x){printf("B(%d)\n",x);}};
struct W:B{using B::B;int w=1;}; struct Q:B{int q=3;Q(){printf("Q()\n");}};
struct R:Q,W{using W::W;};
int main(){R r(5);printf("r %d %d %d\n",r.W::b,r.Q::b,r.q);}
