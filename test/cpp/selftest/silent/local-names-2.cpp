// cpp-this-param-1224: local-names' other half, functions with no explicit object parameter
extern "C" int printf(const char*,...);
inline int a(int k){auto f=[](auto&self,int n)->int{static int z=1;return z+n+(int)sizeof(self);};return f(f,k);}
inline int b(int k){auto f=[k](auto self,auto s2){auto g=[&](auto s3,int e){return e+k;};return g(g,1);};return f(f,&f);}
struct S{int v;int f()&{return [&](int k){return s()+k;}(1);}int s(){return v;}int f()&&{return [](int k){return k;}(2);}int w()volatile{struct L{struct M{int q;}m;static int t(L*,M*,L::M){return 3;}};return L::t(0,0,{});}int x()const volatile&{static int y=4;return y;}
template<class U>int r(U)const&{struct Lc{int z;};auto h=[](auto a,Lc*,Lc){return a.z;};return h(Lc{5},(Lc*)0,Lc{});}template<class U>int q(U)requires(sizeof(U)==4){return [](U u){return (int)u;}(6);}};
inline int c(int k){struct A{int i;A*n;A(int x):i(x),n(this){}int operator()(A*a,A&b)const{return a->i+b.i;}struct B{A*a;B*b;int g(A x,B*y){return x.i;}};};A x(k);A::B y{&x,0};return x(&x,x)+y.g(x,&y);}
template<class T>inline int d(T t){auto g=[](auto l,T u)->int{return l(u);};auto h=[t](T u){return (int)(u+t);};return g(h,t);}
inline auto e(){return [](auto s,auto o){return s.v+o.v;};}inline int e2(){auto p=e();struct Z{int v;};return p(Z{1},Z{2});}
int main(){S s{4};volatile S vs{5};printf("%d %d %d %d %d %d\n",a(1),b(2),s.f(),S{1}.f(),vs.w(),vs.x());printf("%d %d %d %d %d\n",s.r(1),s.q(1),c(3),d(4),e2());}
