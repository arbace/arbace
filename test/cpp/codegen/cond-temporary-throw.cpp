// cpp-cond-temporary-1224: silent/cond-temporary with exceptions: a temporary an arm of ?: makes lives as long as the reference bound through it ([class.temporary]/6), clang++ 23's output;
// g++ 15.2 ends some of them with the declaration and reads dead objects
extern "C" int printf(const char*,...);
struct T{int t;T(int k):t(k){printf("+%d",k);}T(const T&o):t(o.t){printf("c");}T(T&&o):t(o.t){printf("m");}~T(){printf("-%d",t);t=0;}int g()const{return t;}};T mk(int k){return T(k);}struct D{int z=0;T a;T b[2];D(int k):a(k),b{k+1,k+2}{}};struct E:T{int e=1;E(int k):T(k){}};struct Ag{const T&r;int k;};struct Big{T x{90};T y{91};};T thr(int k){if(k==13)throw k;return T(k);}
#define L(e) {printf("{");e;printf("[%d]",k.t);printf("}");}printf("\n");
const T gc(1);const T&gs=gc.t==1?static_cast<const T&>(mk(100)):gc;const T&gu=gc.t==0?static_cast<const T&>(mk(101)):gc;
int f(int n){T c(1);T&&xc=static_cast<T&&>(c);
L(const T&k=n?static_cast<const T&>(mk(2)):c)L(const T&k=n?c:static_cast<const T&>(mk(3)))L(const T&k=(const T&)(n?c:static_cast<const T&>(mk(4))))
L(T&&k=n?static_cast<T&&>(mk(5)):static_cast<T&&>(mk(6)))L(const T&k=n?mk(7):c)L(const T&k=n?(n>1?static_cast<const T&>(mk(8)):static_cast<const T&>(mk(9))):c)
L(const T&k=n?(mk(10),static_cast<const T&>(mk(11))):c)L(const T&k=(n?static_cast<const D&>(D(12)):static_cast<const D&>(D(16))).a)L(const T&k=(n?static_cast<const D&>(D(20)):static_cast<const D&>(D(30))).b[1])L(const T&k=n?static_cast<const T&>(E(40)):c)
L(const T&k=n?static_cast<const D&>(D(50)).a:c)L(const T&k=(n?mk(60):mk(61)))L(const T&k=n?static_cast<const T&>(mk(mk(62).t)):c)
{printf("{");Ag a{n?static_cast<const T&>(mk(70)):c,1};printf("[%d]",a.r.t);printf("}\n");}{printf("{");Ag a=n?Ag{mk(71),1}:Ag{mk(72),2};printf("%d}\n",a.k);}
for(int i=0;i<4;i++){const T&k=i%2?static_cast<const T&>(mk(80+i)):c;if(i==2)continue;printf("[%d]",k.t);}printf("\n");
{static const T&k=n?static_cast<const T&>(mk(110+n)):c;printf("[%d]\n",k.t);}
try{const T&k=n?static_cast<const T&>(mk(120)):c;const T&j=n?static_cast<const T&>(thr(13)):c;printf("%d%d",k.t,j.t);}catch(int e){printf("e%d\n",e);}
try{const T&k=n?static_cast<const T&>(mk(121)):c;thr(13);printf("%d",k.t);}catch(int e){printf("e%d\n",e);}
if(const T&k=n?static_cast<const T&>(mk(130)):c;k.t){printf("[%d]",k.t);}printf("\n");int s=(n?static_cast<const T&>(mk(140)):c).g();printf("%d\n",s);
return 0;}
int main(){printf("%d %d\n",gs.t,gu.t);f(0);printf("==\n");f(1);printf("==\n");f(2);}
