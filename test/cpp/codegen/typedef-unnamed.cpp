// cpp-headers-8-1224: several names of one unnamed class or enumeration in a typedef, the first a pointer, an array or const ([dcl.typedef]/9: the first
// name declared to be that class names it); each name after the first had been a class of its own, and refused
extern "C" int printf(const char*,...);
typedef struct{int v;}Q,*P;typedef struct{int v;}*P2,Q2,R2;typedef const struct{int g()const{return 5;}}A;typedef struct{int v;}Ar[2],En;typedef enum{x1=3}E,*Ep;typedef union{int i;float f;}U,Ua[3],&Ur;typedef volatile struct{int v;}V;typedef struct{int v;}*Only;typedef int Fn(int);
struct S{typedef struct{int w;}*P,T;typedef enum{a=6,b}G,H;T t;P p(){return &t;}H h(){return b;}};
void f(P p,P2 q,Q2*r,R2&s,const A&a,Ar&ar,E e,Ep ep,U*u,Ua&ua,Ur ur,V*v,S::P sp,S::T&st,S::H h){printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",p->v,q->v,r->v,s.v,a.g(),ar[1].v,e,*ep,u->i,ua[1].i,ur.i,v->v,sp->w,st.w,h);}
template<class X,class Y>struct Same{static const int v=0;};template<class X>struct Same<X,X>{static const int v=1;};
int main(){Q q{1};Q2 q2{2};R2 r2{3};A a;Ar ar{{4},{7}};E e=x1;U u;u.i=8;Ua ua;ua[1].i=9;V v{10};S s{{11}};f(&q,&q2,&r2,q2,a,ar,e,&e,&u,ua,u,&v,s.p(),s.t,s.h());printf("%d%d%d%d %d %d\n",Same<Q2,R2>::v,Same<P2,Q2*>::v,Same<En[2],Ar>::v,Same<E*,Ep>::v,(int)sizeof(Fn*),(int)sizeof(Only));
{typedef struct{int v;}L,*Lp;L l{12};Lp p=&l;typedef const struct{int z;}C;C c{13};printf("%d %d\n",p->v,c.z);}}
