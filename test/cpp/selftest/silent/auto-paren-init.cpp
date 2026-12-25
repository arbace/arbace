// cpp-census-1225: auto t(e) of a class, a lambda, a pack of one
extern "C" int printf(const char*,...);template<class T>constexpr T&&mv(T&t){return static_cast<T&&>(t);}
struct X{int v;X(int a):v(a){}explicit X(const X&o):v(o.v+100){}X(X&&o):v(o.v+10){}};struct M{int k=5;};
M gm;auto gc(gm);static const auto gs(gm);auto gi(7);X mk(){return X(1);}
template<class...A>int pk(A...a){auto t(a...);return sizeof t;}
int n;int&nx(){++n;return n;}struct B{static inline auto s=3.5;};
int main(){X x(1);auto a(x);auto b(mv(x));auto c(mk());printf("%d %d %d\n",a.v,b.v,c.v);auto l([](int i){return i*2;});printf("%d\n",l(4));auto&r(x);r.v=9;auto*p(&x);printf("%d %d\n",x.v,p->v);
auto u(nx());auto&w(nx());w=40;printf("%d %d\n",u,n);const auto k(M{6});static auto sm(M{8});printf("%d%d%d%d%d\n",k.k,sm.k,gc.k,gs.k,gi);auto s("abc");printf("%s %g\n",s,B::s);printf("%d\n",pk(3.0));
decltype(auto) q(x);printf("%d\n",(int)sizeof q);if(auto z(M{3});z.k)printf("%d\n",z.k);auto t1(1),t2(2);printf("%d\n",t1+t2);auto h(true?x.v:2);printf("%d\n",h);}
