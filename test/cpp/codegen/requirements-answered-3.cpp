// cpp-requires-1224, from the branch's second reading, its programs: who asks for a private destructor (f1), a befriended specialization's written
// arguments (r2), what throws in noexcept(e): throw, dynamic_cast, typeid(*p), delete, temporaries' destructors (r3, g1), prvalues below the
// top of an expression (r6), ?: between a class and a pointer (r1), De * and Ba * to void * (i3), &T::b of a bit-field or a reference (a16, e1).
#include <compare>
#include <cstdio>
#include <new>
#include <type_traits>
#include <typeinfo>
#include <utility>
#define Q(n,...) printf("%d %s\n",(int)(__VA_ARGS__),n)
namespace r1 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
int X[4];const int*cx=X+3;struct Ba{int v=1;};struct De:Ba{int w=2;}de;struct CD{operator De*(){return &de;}};struct Cn{operator int*(){return X;}operator const int*()const{return X+1;}};struct Co{operator const int*()const{return X+1;}operator int*()const{return X;}};struct Cl{operator int*(){return X;}operator long*(){return 0;}};struct Cv{operator void*(){return X+2;}};struct Cr{int*p=X+1;operator int*&(){return p;}};struct Cc{operator const int*(){return X+1;}};struct Cx{explicit operator int*(){return X;}operator const int*(){return X+1;}};struct Cg:Cn{};struct Ch:Cn{operator int*(){return X+3;}};struct Cm{int m;operator int Cm::*(){return &Cm::m;}};using Fp=int(*)(int);struct Cf{operator Fp(){return 0;}};struct Cb{operator bool(){return true;}operator int*(){return X;}};struct Ci{operator int(){return 3;}operator int*(){return X;}};struct Cvl{operator volatile int*(){return X;}};
template<class T>concept Z=requires(T t,bool b){b?t:0;};template<class T>concept N=requires(T t,bool b){b?t:nullptr;};template<class T,class P>concept PP=requires(T t,bool b,P p){b?t:p;};
#define T1(C) printf("%d%d %d%d%d%d%d%d %s\n",Z<C>,N<C>,PP<C,int*>,PP<C,const int*>,PP<C,void*>,PP<C,const void*>,PP<C,long*>,PP<C,volatile int*>,#C)
template<class T,class U>void k(const char*n){puts(same<T,U>?n:"other type");}
inline void run() {T1(CD);T1(Cn);T1(const Cn);T1(Co);T1(Cl);T1(Cv);T1(Cr);T1(Cc);T1(Cx);T1(Cg);T1(Ch);T1(Cm);T1(Cf);T1(Cb);T1(Ci);T1(Cvl);Q("base",PP<CD,Ba*>*2+PP<CD,const Ba*>);bool b=X[0]==0;Cn n;const Cn c;Cr r;Cv v;CD d;Ch h;Cc cc;
Q("n",(b?n:0)-X);Q("c",(b?c:0)-X);Q("n rev",(!b?nullptr:n)-X);Q("n int*",(b?n:X)-X);Q("n cint",(b?n:cx)-X);Q("cc int*",(b?cc:X)-X);Q("r",(b?r:nullptr)-X);Q("h",(b?h:0)-X);Q("v",(int*)(b?v:X)-X);Q("v0",(int*)(b?v:0)-X);Q("d",(b?d:0)->w);Q("d Ba",(b?d:(Ba*)0)->v);
k<decltype(b?n:0),int*>("int*");k<decltype(b?c:0),const int*>("const int*");k<decltype(b?n:cx),const int*>("n const int*");k<decltype(b?v:cx),const void*>("const void*");k<decltype(b?r:X),int*>("r int*");k<decltype(b?cc:X),const int*>("cc const int*");}
}
namespace r2 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
template<class T>int g0();template<class T>int g1(T);template<class T,class U>int g2(U);template<class T>int gr(const T&);template<class T>int gp(T*);template<int I>int gi(int);template<class T>struct Bx{};template<class T>int gb(Bx<T>);
class A{int m;friend int g0<int>();friend int g1<char>(char);friend int g2<int>(long);friend int gr<>(const int&);friend int gp<>(int*);friend int gi<3>(int);friend int gb<>(Bx<int>);};
template<class T>int g0(){return requires(A a){a.m;};}template<class T>int g1(T){return requires(A a){a.m;};}template<class T,class U>int g2(U){return requires(A a){a.m;};}template<class T>int gr(const T&){return requires(A a){a.m;};}template<class T>int gp(T*){return requires(A a){a.m;};}template<int I>int gi(int){return requires(A a){a.m;};}template<class T>int gb(Bx<T>){return requires(A a){a.m;};}
template<class T>class D;template<class T>int h(D<T>);template<class T>int hi(D<T>,D<int>);template<class T>class D{int m;friend int h<>(D);friend int hi<T>(D<T>,D<int>);public:};template<class T>int h(D<T>){return requires(D<T>d){d.m;}+2*requires(D<int>d){d.m;}+4*requires(D<char>d){d.m;};}template<class T>int hi(D<T>,D<int>){return requires(D<T>d){d.m;}+2*requires(D<int>d){d.m;};}
namespace n{template<class T>int q(T);}class E{int m;friend int n::q<int>(int);public:struct In{};friend int g1<In>(In);template<class T>friend int al(T);};template<class T>int n::q(T){return requires(E e){e.m;};}template<class T>int al(T){return requires(E e){e.m;};}
inline void run() {Q("g0 int",g0<int>());Q("g0 char",g0<char>());Q("g1 char",g1('c'));Q("g1 int",g1(1));Q("g2 int long",g2<int>(1L));Q("g2 char long",g2<char>(1L));Q("g2 int int",g2<int>(1));Q("gr int",gr(1));Q("gr char",gr('c'));Q("gp int",gp((int*)0));Q("gp char",gp((char*)0));Q("gi 3",gi<3>(0));Q("gi 4",gi<4>(0));Q("gb int",gb(Bx<int>()));Q("gb char",gb(Bx<char>()));Q("h int",h(D<int>()));Q("h char",h(D<char>()));Q("hi int",hi<int>(D<int>(),D<int>()));Q("hi char",hi<char>(D<char>(),D<int>()));Q("q int",n::q(1));Q("q char",n::q('c'));Q("al",al(1));}
}
namespace r3 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct TD{int v=1;TD()noexcept{}TD(const TD&)noexcept{}~TD()noexcept(false){}int m()noexcept{return 1;}static int s()noexcept{return 1;}operator int()noexcept{return 1;}void*operator new(size_t,int*p)noexcept{return p;}void operator delete(void*)noexcept{}};struct Ok{Ok()noexcept{}~Ok(){}int m()noexcept{return 1;}};struct Pv{virtual~Pv(){}};struct Pd:Pv{};struct WT{WT(TD)noexcept{}};struct WC{WC(const TD&)noexcept{}WC(int)noexcept{}};struct CT{operator TD()noexcept{return TD();}};struct Tm{TD t;int k;};struct SO{static void*operator new(size_t)noexcept{return 0;}SO()noexcept{}static void operator delete(void*)noexcept{}};
int da(int,TD=TD())noexcept{return 0;}int dr(const TD& =TD())noexcept{return 0;}int bv(TD)noexcept{return 0;}int ok(Ok)noexcept{return 0;}int fi(int)noexcept{return 0;}TD mk()noexcept{return TD();}int&&rr()noexcept;
template<class T>concept R1=requires(T t){{t}noexcept;};template<class T>concept R2=requires{{throw T()}noexcept;};template<class T>concept R3=requires{{new T}noexcept;};template<class T>concept R4=requires(T*p){{delete p}noexcept;};template<class T>concept R5=requires(Pv&p){{dynamic_cast<T&>(p)}noexcept;};template<class T>concept R6=requires(T*p){{typeid(*p)}noexcept;};template<class T>concept R7=requires(T t){{t.m()}noexcept;{T::s()}noexcept;};template<class T>concept R8=requires{{[](T)noexcept{}}noexcept;};template<class T>concept R9=requires{{sizeof(T{})}noexcept;};template<class T>concept RA=requires(T a){{a=a}noexcept;};template<class T>concept RB=requires{{T{}.v}noexcept;};
inline void run() {Q("plain throw",noexcept(throw 1));Q("plain typeid",noexcept(typeid(*dv<Pd*>())));Q("const cond throw",noexcept(true?1:throw 1));bool b=true;int z=0;TD t;CT c;auto l=[](TD)noexcept{};Q("lambda arg",noexcept(l(t)));Q("lambda",noexcept([t]{}));Q("comma",noexcept(TD(),1));Q("cond",noexcept(b?TD():TD()));Q("cond lv",noexcept(b?t:t));Q("member",noexcept(TD().m()));Q("field",noexcept(TD().v));Q("lv member",noexcept(t.m()));Q("static of temp",noexcept(TD().s()));Q("to int",noexcept(fi(TD())));Q("void cast",noexcept((void)TD()));Q("sizeof",noexcept(sizeof(TD{})));Q("default arg",noexcept(da(1)));Q("default ref",noexcept(dr()));Q("by value",noexcept(bv(t)));Q("ok",noexcept(ok(Ok())));Q("ok temp",noexcept(Ok().m()));Q("conv",noexcept((TD)c));Q("bind",noexcept(static_cast<const TD&>(TD())));Q("bind mk",noexcept(fi(mk().v)));Q("placement",noexcept(new(&z)TD()));Q("nothrow new",noexcept(new(std::nothrow)Ok));Q("own new",noexcept(new SO));Q("delete TD",noexcept(delete &t));Q("delete Ok",noexcept(delete (Ok*)0));Q("aggregate",noexcept(Tm{TD(),1}));Q("list",noexcept(WC({1})));Q("WT",__is_nothrow_constructible(WT,TD));Q("WT expr",noexcept(WT(t)));Q("WC",__is_nothrow_constructible(WC,const TD&));Q("WC int",__is_nothrow_constructible(WC,int));Q("typeid",noexcept(typeid(TD())));Q("dyn",noexcept(dynamic_cast<Pd&>(dv<Pv&>())));Q("dyn ptr",noexcept(dynamic_cast<Pd*>(&dv<Pv&>())));Q("assign",__is_nothrow_assignable(TD&,TD));
Q("R1",R1<TD>);Q("R2",R2<Ok>);Q("R3",R3<Ok>*2+R3<SO>);Q("R4",R4<Ok>*4+R4<TD>*2+R4<int>);Q("R5",R5<Pd>);Q("R6",R6<Pd>*2+R6<Ok>);Q("R7",R7<TD>);Q("R8",R8<TD>);Q("R9",R9<TD>);Q("RA",RA<TD>);Q("RB",RB<TD>);}
}
namespace r6 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct Pv{private:~Pv();public:static Pv mk();int v;friend struct Fr;};struct Dl{~Dl()=delete;static Dl mk();int v;operator int();};struct Hp{Pv p;};struct Pc{Pc();protected:~Pc();};struct Sb:Pc{template<class T>static int k(){return requires{T();};}};struct Fr{template<class T>static int k(){return requires{T::mk();};}};
template<class T>concept A=requires{T();};template<class T>concept B=requires{T::mk();};template<class T,class U>concept Is=__is_same(T,U);template<class T>concept C=requires{{T::mk()}->Is<T>;};template<class T>concept D=requires{T::mk().v;};template<class T>concept E1=requires{(int)T::mk();};template<class T>concept F=requires(const T&r,void(*f)(const T&)){f(T::mk());};template<class T>concept G=requires(T&t){t.v;};template<class T>concept H=requires{new T;};template<class T>concept I=requires{sizeof(T::mk());};template<class T>concept Kk=requires(void(*f)(T),T(*g)()){f(g());};template<class T>concept L=requires{T::mk(),1;};template<class T>concept M=requires{1,T::mk();};template<class T>concept N=requires(T*p){p->~T();};template<class T>concept O=requires{(void)T::mk();};
inline void run() {printf("%d%d %d%d %d%d%d%d%d%d%d%d%d%d%d\n",A<Pv>,A<Pc>,B<Pv>,B<Dl>,C<Pv>,C<Dl>,D<Pv>,D<Dl>,E1<Dl>,F<Pv>,F<Dl>,G<Pv>,H<Pv>,H<Dl>,I<Pv>);printf("%d%d%d %d%d %d%d %d%d %d%d\n",0,Sb::k<Pc>(),Fr::k<Pv>(),L<Pv>,L<Dl>,M<Pv>,M<Dl>,N<Pv>,N<Dl>,O<Pv>,O<Dl>);}
}
namespace f1 {
class P{~P(){}public:P(){}static P mk(){return P();}friend struct Fr;friend int ff();friend int fo(const P&);template<class T>friend int ft(T*);template<class T>static int own(){return requires{T();}+2*requires{T::mk();}+4*requires{{T()}noexcept;};}struct Nn{template<class T>static int k(){return requires{T();};}};};
struct Fr{template<class T>static int k(){return requires{T();}+2*requires{T::mk();};}};template<class T>int ft(T*){return requires{T();}+2*requires{T::mk();};}template<class T>int nf(T*){return requires{T();}+2*requires{T::mk();};}int ff(){return [](auto p){return 0;}((P*)0)+[]<class T>(T*){return requires{T();}+2*requires{T::mk();};}((P*)0);}
class Pr{protected:~Pr(){}public:Pr(){}};struct Dv:Pr{template<class T>static int k(){return requires{T();};}};template<class T>struct Bx{static int k(){return requires{T();};}};class Pb{~Pb(){}friend struct Bx<Pb>;};
inline void run() {Q("own",P::own<P>());Q("nested",P::Nn::k<P>());Q("friend",Fr::k<P>());Q("friend tmpl",ft((P*)0));Q("not friend",nf((P*)0));Q("lambda in friend",ff());Q("derived self",Dv::k<Dv>());Q("derived base",Dv::k<Pr>());Q("friend spec",Bx<Pb>::k());Q("Bx P",Bx<P>::k());Q("Bx Dv",Bx<Dv>::k());}
}
namespace g1 {
struct V { virtual ~V(); }; struct N {}; V *p(); V &r(); N *q(); struct TF { ~TF() noexcept(false); }; struct NF { ~NF(); }; struct DF { static void operator delete(void *) noexcept(false); }; struct VF { virtual ~VF() noexcept(false); };
inline void run() { extern V *vp; extern V &vr; extern N *np; extern TF *tf; extern NF *nf; extern DF *df; extern VF *vf; extern int *ip; int i = 0;
  printf("%d%d%d%d%d%d%d ", noexcept(typeid(*vp)), noexcept(typeid(vr)), noexcept(typeid(*np)), noexcept(typeid(vp[1])), noexcept(typeid(*&vr)), noexcept(typeid((*vp))), noexcept(typeid(V)));
  printf("%d%d%d%d%d%d ", noexcept(delete tf), noexcept(delete[] tf), noexcept(delete nf), noexcept(delete df), noexcept(delete vf), noexcept(delete ip));
  printf("%d%d%d%d\n", noexcept(throw), noexcept(i ? 1 : throw 2), noexcept(dynamic_cast<VF *>(vp)), noexcept(dynamic_cast<V &>(vr))); }
}
namespace a16 {
struct D; struct G { int b : 3; }; struct Cn { operator int() const { return 2; } }; struct Ex { explicit operator int *() const { return nullptr; } }; enum En { e0 };
template <class T> constexpr int r1() { return requires (T c) { new int[c]; }; } template <class T> constexpr int r2() { return requires (T c) { static_cast<const int *>(c); }; }
template <class T> constexpr int r3() { return requires (T c) { &T::b; }; } template <class T> constexpr int r4() { return requires (T c) { new T(c); new auto(c); }; } template <class T> constexpr int r5() { return requires { new T[2]{1, 2, 3}; }; } template <class T> constexpr int r6() { return requires { T{1}; }; }
inline void run() { printf("%d %d %d %d %d %d\n", r1<Cn>(), r2<Ex>(), r3<G>(), r4<int>(), r5<int>(), r6<En>()); }
}
namespace e1 {
struct G { int b : 3; int m; int &r; union { int u; int v : 2; }; static int s; int f(); }; struct H : G {}; struct N { int m : 1; }; struct O { int m; };
template <class T> concept B = requires { &T::b; }; template <class T> concept M = requires { &T::m; }; template <class T> concept R = requires { &T::r; }; template <class T> concept U = requires { &T::u; };
template <class T> concept V = requires { &T::v; }; template <class T> concept S = requires { &T::s; }; template <class T> concept F = requires { &T::f; };
template <class T, class = decltype(&T::m)> constexpr int has(int) { return 1; } template <class T> constexpr int has(...) { return 0; }
inline void run() { printf("%d%d%d%d%d%d%d ", B<G>, M<G>, R<G>, U<G>, V<G>, S<G>, F<G>); printf("%d%d%d%d ", B<H>, M<H>, R<H>, V<H>); printf("%d%d %d%d%d\n", M<N>, M<O>, has<G>(0), has<N>(0), has<O>(0)); }
}
namespace i3 {
struct Ba{int i;};struct De:Ba{};struct J{operator De*(){static De d{7};return &d;}operator Ba*(){static Ba b{8};return &b;}};struct L{operator int*(){static int x=5;return &x;}operator long*(){static long y=6;return &y;}};int f(void*p){return *(int*)p;}
inline void run(){J j;printf("%d\n",f(j));void*p=j;printf("%d\n",*(int*)p);}
}
int main() { i3::run(); r1::run(); r2::run(); r3::run(); r6::run(); f1::run(); g1::run(); a16::run(); e1::run(); }
