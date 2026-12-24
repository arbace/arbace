// cpp-this-param-1224: lambdas with an explicit object parameter: recursion, captures through it (by copy, by reference, `this`, init-captures),
// a closure inside one, a class derived from the closure;
// clang++ 23's output (g++ 15.2 crashes on p3's `[this](this auto s, int n)`, and prints the same without p3)
extern "C" int printf(const char *, ...);
namespace p0 {
template<class...F>struct Ov:F...{using F::operator()...;};
int run(){auto f=[](this auto self,int n)->int{return n<=1?1:n*self(n-1);};printf("%d\n",f(5));auto fib=[](this auto f,int n)->int{return n<2?n:f(n-1)+f(n-2);};printf("%d\n",fib(10));return 0;}
}
namespace p1 {
template<class...F>struct Ov:F...{using F::operator()...;};
int run(){int k=3;auto g=[k](this auto&&self,int n)->int{return n==0?k:self(n-1)+k;};printf("%d\n",g(2));return 0;}
}
namespace p2 {
template<class...F>struct Ov:F...{using F::operator()...;};
int run(){int k=3;auto h=[k,m=4](this const auto&self){return k*m;};printf("%d\n",h());auto i=[=](this auto self){return k+1;};printf("%d\n",i());return 0;}
}
namespace p3 {
template<class...F>struct Ov:F...{using F::operator()...;};
int run(){struct Z{int v=6;int m(){return [this](this auto s,int n)->int{return n?s(n-1)+v:v;}(2);}};printf("%d\n",Z().m());return 0;}
}
namespace p4 {
struct C{int n=0;C(){}C(const C&o):n(o.n){printf("c");}C(C&&o):n(o.n){o.n=-1;printf("m");}~C(){printf("~");}};
int run(){int k=3;auto l=[k](this auto&self,int d)->int{return d?self(d-1)+k:k;};printf("%d\n",l(2));struct F:decltype(l){};F f{l};printf("%d\n",f(1));return 0;}
}
namespace p5 {
struct C{int n=0;C(){}C(const C&o):n(o.n){printf("c");}C(C&&o):n(o.n){o.n=-1;printf("m");}~C(){printf("~");}};
int run(){int k=3;auto m=[&k](this auto self,int d)->void{k++;if(d)self(d-1);};m(3);printf("%d\n",k);return 0;}
}
namespace p6 {
struct C{int n=0;C(){}C(const C&o):n(o.n){printf("c");}C(C&&o):n(o.n){o.n=-1;printf("m");}~C(){printf("~");}};
int run(){int k=3;int&r=k;C c;c.n=6;auto g=[=](this auto&&self,int d)->int{if(d)return self(d-1);return r+k+c.n;};int z=g(2);printf(" %d\n",z);k=0;z=g(0);printf(" %d %d\n",z,k);return 0;}
}
namespace p7 {
struct C{int n=0;C(){}C(const C&o):n(o.n){printf("c");}C(C&&o):n(o.n){o.n=-1;printf("m");}~C(){printf("~");}};
int run(){int k=3;auto sz=[a=1l,k](this auto self){return (int)sizeof(self);};printf("%d %d\n",sz(),(int)sizeof(sz));auto st=[](this auto,int x){return x;};printf("%d\n",st(4));auto nx=[u=2](this const auto&s,int d=9){return u+d;};printf("%d\n",nx());return 0;}
}
namespace p8 {
struct C{int n=0;C(){}C(const C&o):n(o.n){printf("c");}C(C&&o):n(o.n){o.n=-1;printf("m");}~C(){printf("~");}};
int run(){auto ge=[](this auto&&self,auto x,auto...y)->int{if constexpr(sizeof...(y)>0)return x+self(y...);else return x;};printf("%d\n",ge(1,2,'a'));return 0;}
}
namespace p9 {
int run(){int k=3;auto n=[k](this auto&&self,int d){auto in=[&](int e){return k+e;};return in(d);};printf("%d\n",n(4));return 0;}
}
namespace p10 {
int run(){int k=3;auto n=[k](this auto&&self,int d)->int{int q=k;auto in=[&](this auto s,int e)->int{return e?s(e-1)+q:self(0);};return d?in(d):q;};printf("%d\n",n(4));return 0;}
}
int main() { p0::run(); p1::run(); p2::run(); p3::run(); p4::run(); p5::run(); p6::run(); p7::run(); p8::run(); p9::run(); p10::run(); }
