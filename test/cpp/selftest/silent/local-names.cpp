// cpp-this-param-1224: the names of what is local to a function with an explicit object parameter, a ref-qualifier or volatile, and of a closure or a
// local class that its own member takes: g++ 15.2's, and clang++ 23's but for d's
extern "C" int printf(const char*,...);
inline int a(int k){auto f=[](this auto&&self,int n){auto g=[n](int e){return e+n;};return g(2);};return f(k);}
inline int b(int k){auto f=[k](this auto self,int n)->int{auto g=[&](this auto&&s2,int e){return e+n+k;};return g(1);};return f(k);}
struct S{int v;template<class U>int m(this U&&u,int n){auto g=[&](int e){static int z=0;return z+=e+n;};return g(1)+u.v;}int h(this S s){auto g=[=](auto e){return e+s.v;};return g(3);}auto l(this const S&s){return [&](int k){return s.v+k;};}};
inline int c(int k){auto f=[](this auto&&self,auto n)->decltype(n){struct L{int q;int w(this const L&l){return l.q;}};return L{n}.w();};return f(k);}
int main(){S s{4};printf("%d %d %d %d %d %d\n",a(1),b(2),s.m(3),s.h(),s.l()(1),c(5));}
