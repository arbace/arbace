// cpp-lookup-late-2-1225 (a32a's reading): a call of a template's body that depends on no parameter is bound where it is written; f and g of N declared after it are not found
extern "C" int printf(const char*,...);
namespace N{struct D{};int f(D,long){return 1;}template<class A>int g(A,long){return 1;}struct K{D d;D m(){return d;}};}
#define M(x) T(x)
template<class T>int q1(T t){N::K k;N::D&r=k.d;const N::D c[2]={};return f(k.d,1)*1000+f(k.m(),1)*100+f(r,1)*10+f(c[1],1);}
template<class T>int q2(T t){auto a=t;T b=t;using U=T;return f(b,1)*100+f(U(),1)*10+f(a,1);}
template<class T>int q3(T t){return f(M(t),1)*10+g(N::D{},1);}
template<class T>int q4(T t){auto l=[](auto x){return f(x,1);};struct L:N::D{T t;};return l(N::D{})*10+f(L{{},t},1);}
template<class T,int I>int q5(T){N::D d;return f(d,I)*100+f(d,sizeof(T))*10+f(d,1);}
template<class T>struct S{N::D d;int m(){return f(d,1);}static int s(N::D x){return f(x,1);}};
namespace N{int f(D,int){return 2;}template<class A>int g(A,int){return 2;}}
int main(){N::D d;printf("%d %d %d %d %d %d %d\n",q1(1),q2(d),q3(d),q4(d),q5<int,1>(1),S<int>().m(),S<int>::s(d));}
