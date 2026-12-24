// cpp-requires-1224, from the branch's reading: elided braces in new's count (b1, b2), closures' copies and temporaries' destructors in
// noexcept, a static member's late noexcept in its type (b3), a compound requirement's noexcept (b4), ?: between a class of conversions to
// pointers and a null pointer or a pointer, a private destructor (b5), a befriended specialization (c2). new int[t] of a double t is ill-formed
// for g++ and converted by clang++; of a scoped enumeration the other way round: g++'s here.
extern "C" int printf(const char *, ...);
#define Q(n,...) printf("%d %s\n",(int)(__VA_ARGS__),n)
namespace b1 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct P2{int a,b;};
inline void run(){P2*p=new P2[2]{1,2,3,4};int(*q)[2]=new int[2][2]{1,2,3,4};printf("%d%d%d%d %d%d%d%d\n",p[0].a,p[0].b,p[1].a,p[1].b,q[0][0],q[0][1],q[1][0],q[1][1]);P2*r=new P2[2]{{1,2},3,4};printf("%d%d\n",r[1].a,r[1].b);}
}
namespace b2 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct P2{int a,b;}; struct A3{int v[3];};
template<class T> concept EL=requires{new T[2][2]{1,2,3,4};}; template<class T> concept EL5=requires{new T[2][2]{1,2,3,4,5};}; template<class T> concept BR3=requires{new T[2][2]{{1},{2},{3}};}; template<class T> concept BR=requires{new T[2][2]{{1,2},{3,4}};}; template<class T> concept AG=requires{new T[2]{1,2,3,4};}; template<class T> concept AG5=requires{new T[2]{1,2,3,4,5};}; template<class T> concept AM=requires{new T[1]{{1},2};};template<class T> concept A6=requires{new T[2]{1,2,3,4,5,6};};
inline void run(){Q("EL",EL<int>);Q("BR",BR<int>);Q("AG",AG<P2>);Q("AG5",AG5<P2>);Q("AG int",AG<int>);Q("A6",A6<A3>);Q("AM",AM<P2>);}
}
namespace b3 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct Thr{Thr(){}Thr(const Thr&){}Thr(Thr&&){}}; struct TD{~TD()noexcept(false){}}; struct HTD{TD t;}; struct TC{TC(int)noexcept{}~TC()noexcept(false){}}; int tk(const TC&)noexcept{return 0;} int tv(TC)noexcept{return 0;} TD mk()noexcept;
struct S{static void s()noexcept(noexcept(z()));static int z()noexcept;static void u()noexcept;template<class T>static void t(T)noexcept(sizeof(T)==4);}; void fr()noexcept; void S::s()noexcept(noexcept(z())){}
template<class F> concept NC=requires(F f){{f()}noexcept;}; template<class F> concept NM=requires(F&&f){{F(static_cast<F&&>(f))}noexcept;}; template<class T> concept Nd=requires{{T()}noexcept;};
inline void run(){Thr t;auto l=[t]{};Q("closure copy",noexcept(decltype(l)(l)));Q("closure move",noexcept(decltype(l)(static_cast<decltype(l)&&>(l))));Q("closure trait",__is_nothrow_constructible(decltype(l),decltype(l)));Q("closure NM",NM<decltype(l)>);auto h=[k=l]{};Q("closure in closure",noexcept(decltype(h)(h)));struct Hl{decltype(l) m;};Q("closure in struct",__is_nothrow_constructible(Hl,Hl));
Q("temp",noexcept(TD()));Q("temp of member",noexcept(HTD{}));Q("temp arg",noexcept(tk(1)));Q("value arg",noexcept(tv(1)));Q("returned",noexcept(mk()));Q("Nd",Nd<TD>);Q("lvalue",noexcept(dv<TD&>()));
Q("&s",same<decltype(&S::s),void(*)()noexcept>);Q("&u",same<decltype(&S::u),void(*)()noexcept>);Q("&fr",same<decltype(&fr),void(*)()noexcept>);Q("s call",noexcept(S::s()));void(*p)()noexcept=&S::u;(void)p;auto q=&S::u;Q("auto",noexcept(q()));Q("NC",NC<decltype(&S::u)>);Q("(u)",same<decltype((S::u)),void(&)()noexcept>);Q("u",same<decltype(S::u),void()noexcept>);}
TD mk()noexcept{return TD();} int S::z()noexcept{return 0;} void S::u()noexcept{} void fr()noexcept{}
}
namespace b4 {
template<class T,class U> concept Same=__is_same(T,U);
struct X{long b();void d()noexcept;int a()noexcept;}; void ft(int); void tw(int,int);
template<class T> concept N2=requires(T x){{x.b()}noexcept;};template<class T> concept N3=requires(T x){{x.b()}noexcept->Same<long>;};template<class T> concept N4=requires(T x){{x.a()}noexcept;};template<class T> concept N5=requires(T x){{x.b()} noexcept ;};template<class T> concept N6=requires(T x){{ x.b() } noexcept;};template<class T> concept N7=requires(T x){{x.b()}noexcept;{x.a()}noexcept;};
template<class T> concept V1=requires(T x){ft(x.d());};template<class T> concept V2=requires(T x,void(*f)(int)){f(x.d());};template<class U,class T> concept V3=requires(void(*f)(U),T(*g)()){f(g());};template<class T> concept V4=requires(T x){tw(1,x.d());};template<class T> concept V5=requires(T x){int(x.d());};template<class T> concept V6=requires(T x){x.d()+1;};template<class T,class U> concept V7=requires(T(*g)()){static_cast<U>(g());};
inline void run(){Q("N2",N2<X>);Q("N3",N3<X>);Q("N4",N4<X>);Q("N5",N5<X>);Q("N6",N6<X>);Q("N7",N7<X>);Q("V1",V1<X>);Q("V2",V2<X>);Q("V3",V3<int,void>);Q("V3 ok",V3<int,long>);Q("V4",V4<X>);Q("V5",V5<X>);Q("V6",V6<X>);Q("V7",V7<void,int>);}
}
namespace b5 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct C1{operator int*();operator const int*()const;};struct C3{operator void*();};struct Cq{operator int*()const;operator const int*()const;};struct Cb{operator int*();operator long*();};
template<class T>concept T0=requires(T t,bool b){b?t:0;};template<class T>concept Tn=requires(T t,bool b){b?0:t;};template<class T>concept Te=requires(T t,bool b){b?t:nullptr;};template<class T>concept Tc=requires(const T t,bool b){b?t:0;};template<class T>concept Tp=requires(T t,bool b,const int*p){b?t:p;};template<class T>concept Nb=requires(T t){new int[t];};template<class T>concept Pd=requires{T();};class Pv{~Pv();};enum class Sc{a};
inline void run(){Q("T0",T0<C1>);Q("Tn",Tn<C1>);Q("Te",Te<C1>);Q("Tc",Tc<C1>);Q("T0 Cq",T0<Cq>);Q("T0 Cb",T0<Cb>);Q("Tp C1",Tp<C1>);Q("Tp C3",Tp<C3>);Q("Tp Cb",Tp<Cb>);Q("Nb double",Nb<double>);Q("Nb float",Nb<float>);Q("Nb scoped",Nb<Sc>);Q("Nb ptr",Nb<int*>);Q("Nb bool",Nb<bool>);Q("private dtor",Pd<Pv>);}
}
namespace c2 {
template <class T> T &&dv() noexcept;
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
template<class T> int gz(T);class B{int m;friend int gz<>(B);friend int gz<int>(int);};template<class T>int gz(T t){return requires(B b){b.m;};}
inline void run(){Q("gz B",gz(B()));Q("gz int",gz(1));Q("gz char",gz('c'));}
}
int main() { b1::run(); b2::run(); b3::run(); b4::run(); b5::run(); c2::run(); }
