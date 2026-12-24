// cpp-inherit-virtual-1224: a58e's second reading of 41f4b08e29 (m3.cpp): the named base two virtual steps up, beside L and Q and as a virtual base; <cstdio> for extern "C" printf
extern "C" int printf(const char *, ...);
struct B{int b;B():b(-1){printf("B()\n");}B(int x):b(x){printf("B(%d)\n",x);}};
struct V:virtual B{using B::B;int v=5;};
struct L:virtual V{int l=1;L(){printf("L()\n");}};
struct W:virtual V{using V::V;int w=6;};
struct X:L,W{using W::W;int x=9;};
struct Q:virtual B{int q=3;Q(){printf("Q()\n");}};
struct R:Q,W{using W::W;int r=4;};
struct S:virtual Q,virtual W{using W::W;int s=4;};
int main(){X x(4);printf("x %d %d %d %d %d\n",x.b,x.v,x.l,x.w,x.x);R r(5);printf("r %d %d %d %d %d\n",r.b,r.v,r.q,r.w,r.r);S s(6);printf("s %d %d %d %d %d\n",s.b,s.v,s.q,s.w,s.s);}
