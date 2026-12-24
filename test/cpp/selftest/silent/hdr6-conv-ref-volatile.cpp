// cpp-headers-6-1224 (a58e's reading, loud): a reference bound to a conversion function's result, the implicit object
// parameter's whole binding ranked, [over.ics.rank]/3.2.6: `r(ff)` of r(const int &) for an F of `operator int &() const
// volatile` beside `operator const int &() const` the second's, a volatile F's `int &` the first's; a58e's z-c3 (g++ 15.2's and
// clang++'s output alike). Before, an ambiguous conversion.
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
struct A{operator int()const{return 1;}operator int()const volatile{return 2;}operator int()volatile{return 3;}operator int(){return 4;}};struct B{template<class T>operator T()const volatile{return T(5);}operator int()const{return 6;}};struct C{template<class T>operator T()const{return T(7);}operator int()const volatile{return 8;}};struct D{operator long()const{return 9;}operator int()const volatile{return 10;}};struct E{operator int()volatile{return 11;}operator double()const{return 12.5;}};struct F{operator int&()const volatile{static int x=13;return x;}operator const int&()const{static int x=14;return x;}};struct G{operator int()const&{return 15;}operator int()&&{return 16;}operator int()const volatile&{return 17;}};struct H{explicit operator bool()const{return true;}explicit operator bool()const volatile{return false;}};struct I:A{};struct J{operator int*()const volatile{static int x=18;return &x;}operator const int*()const{static int x=19;return &x;}};
int f(int){return 1;}int f(long){return 2;}int g(double){return 3;}int r(const int&x){return x;}template<class T,class U>concept Cv=requires(T&t,void(*k)(U)){k(t);};struct W{operator int()const{return 20;}};
int main(){F ff;volatile F vf;int&rf=vf;P("vF",rf);P("F",r(ff));}
