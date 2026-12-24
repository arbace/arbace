// cpp-cond-temporary-1224: the same through (), casts, comma, members, .*, range-for, loops, goto, switch, templates and closures; clang++ 23's output
extern "C" int printf(const char*,...);
struct T{int t;T(int k):t(k){printf("+%d",k);}T(const T&o):t(o.t){printf("c");}~T(){printf("-%d",t);t=0;}operator bool()const{return t;}};T mk(int k){return T(k);}struct D:T{T a[2];D(int k):T(k),a{k+1,k+2}{}};struct R{T v[2];const T*begin()const{return v;}const T*end()const{return v+2;}};R mr(int k){return R{{k,k+1}};}struct H{const T&r;H(const T&x):r(x){}};
#define L(e) {printf("{");e;printf("[%d]",k.t);printf("}\n");}
template<class U>int tf(int n,U&c){const U&k=n?static_cast<const U&>(mk(90)):c;printf("[%d]",k.t);return k.t;}
int f(int n){const T c(1);const R cr{{2,3}};const int im=2;int T::*p=&T::t;const D cd(5);
L(const T&k=(((n?(static_cast<const T&>((mk(10)))):c))))L(const T&k=const_cast<const T&>(n?static_cast<const T&>(mk(11)):c))L(const T&k=(n?static_cast<const D&>(D(20)):cd).a[1])
L(const T&k=n?(c,(mk(12),static_cast<const T&>(mk(13)))):(n?c:(mk(14),static_cast<const T&>(mk(15)))))
{const int&k=(n?static_cast<const T&>(mk(16)):c).t;printf("[%d]",k);}printf("\n");{const int&k=(n?static_cast<const T&>(mk(17)):c).*p;printf("[%d]",k>=0);}printf("\n");
for(auto&x:n?static_cast<const R&>(mr(30)):cr)printf("(%d)",x.t);printf("\n");{H h(n?static_cast<const T&>(mk(40)):c);printf("h");}printf("\n");tf(n,c);printf("\n");{const T&k=n==0?c:n==1?static_cast<const T&>(mk(50)):static_cast<const D&>(D(60));printf("[%d]",k.t);}printf("\n");
{const T&k=mk(70)?:c;printf("[%d]",k.t);}printf("\n");{const int&k=n?static_cast<const int&>(im+n):im;const long&q=n?(const long&)im:7L;printf("%d %ld\n",k,q);}
int i=0;{const int&k=mk(18).*p;printf("[%d]",k);}again:{const T&k=i==1?static_cast<const T&>(mk(80)):c;printf("[%d]",k.t);if(++i<3)goto again;}printf("\n");
switch(const T&k=n?static_cast<const T&>(mk(85)):c;k.t){case 1:printf("one");break;default:printf("other");}printf("\n");auto g=[n](const T&c)->int{const T&k=n?static_cast<const T&>(mk(86)):c;return k.t;};printf("%d\n",g(c));{const T&k=n?static_cast<const T&>(mk(87)):c;if(n)return k.t;}return 0;}
int main(){for(int n=0;n<3;n++)printf("==%d\n",f(n));}
