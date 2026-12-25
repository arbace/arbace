// cpp-census-2-1225: __builtin_bit_cast at run time, std::bit_cast's and std::endian programs' (<bit>); refused by name before
extern "C" int printf(const char*,...); extern "C" void*memcpy(void*,const void*,unsigned long);
template<class T,class F>constexpr T bc(const F&f)noexcept{return __builtin_bit_cast(T,f);}
struct A{int a,b;};struct C8{unsigned char c[8];};struct alignas(16)Q{long x,y;};struct C16{char c[16];};struct E{};struct E2{};enum class En:short{a=4};struct B{bool b;};struct M{float f;int:0;};struct F2{float x,y;};struct D3{double a;char*p;int k;};
A mk(){printf("mk ");return{3,4};}int g(A a){return a.a*10+a.b;}int side(int&i){return ++i;}
constexpr unsigned cu=bc<unsigned>(1.5f);static_assert(cu==0x3fc00000u);
int main(){float f=1.0f;double d=-2.5;printf("%x %lx\n",bc<unsigned>(f),bc<unsigned long>(d));A a{1,2};long l=bc<long>(a);printf("%lx %d\n",l,g(bc<A>(l+1)));
C8 c=bc<C8>(d);printf("%d %d %g\n",c.c[7],c.c[6],bc<double>(c));C16 z=bc<C16>(Q{5,6});printf("%ld %d\n",bc<Q>(z).y,z.c[8]);
printf("%d %d\n",g(__builtin_bit_cast(A,mk())),__builtin_bit_cast(int,side(a.a)));printf("%d %d %d\n",(int)bc<En>((short)4),bc<bool>((char)1),(int)bc<char>(B{true}));
void*p=&f;printf("%d %d\n",bc<unsigned long>(p)==(unsigned long)p,bc<float*>(p)==&f);int ar[2]={7,8};printf("%d %x\n",__builtin_bit_cast(A,ar).b,cu);F2 q=bc<F2>(1.0);printf("%g %g\n",q.x,q.y);D3 o{1.5,(char*)p,9};D3 o2=bc<D3>(o);printf("%d %d\n",o2.k,o2.p==p);
bc<E>(E2{});int(*fp)(A)=g;auto u=bc<unsigned long>(fp);printf("%d\n",bc<int(*)(A)>(u)(a));int A::*mp=&A::b;printf("%ld\n",bc<long>(mp));const A ca{8,9};A&&r=__builtin_bit_cast(A,ca);r.a++;printf("%d %d\n",r.a,ca.a);printf("%d\n",__builtin_bit_cast(A,ca).b);bool t=f>0;printf("%d\n",g(t?bc<A>(ca):mk()));}
