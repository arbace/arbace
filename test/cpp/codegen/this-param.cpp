// cpp-this-param-1224: C++23's explicit object parameter in member functions and templates: by value, by reference, deduced, on a
// derived object, its address a function pointer, operators, conversions, assignment, defaults, overloads; an `int operator<=>`
extern "C" int printf(const char *, ...);
namespace p0 {
struct S{int v;int a(this S&s,int k){return s.v+k;}int b(this const S&s){return s.v*2;}int c(this S s){s.v++;return s.v;}int d(this S&&s){return s.v+100;}int d(this S&s){return s.v+200;}int e(this int k){return k+1;}operator int()const{return v*3;}int g(){return a(1)+b();}static int st(){return 9;}int i(this const S&self){return self.v+self.st()+self.b();}};
struct T:S{};
int run(){S s{5};const S c{6};printf("%d %d %d %d %d %d %d\n",s.a(1),s.b(),s.c(),s.v,s.d(),S{7}.d(),s.e());printf("%d %d %d\n",s.g(),c.b(),c.i());T t{{8}};printf("%d %d %d\n",t.a(1),t.b(),T{{9}}.d());int(*p)(S&,int)=&S::a;int(*q)(const S&)=&S::b;printf("%d %d %d\n",p(s,3),q(c),(*p)(t,0));return 0;}
}
namespace p1 {
template<class T>struct R{using t=T;};
struct B{int v;template<class Self>auto&&get(this Self&&self){return static_cast<Self&&>(self).v;}template<class S>int kind(this S&&){return 1;}template<class S>int kind(this S&s)requires(sizeof(S)>4){return 2;}auto val(this auto self){self.v+=10;return self;}template<class S,class...A>int sum(this const S&s,A...a){return (s.v+...+a);}int over(this auto&&s,int){return 1;}int over(this auto&&s,long){return 2;}};
struct D:B{int w=7;int id(){return 5;}};struct Crtp{template<class S>int call(this S&s){return s.id();}template<class S>int operator[](this S&&s,int i){return i+s.id();}template<class S>S&operator++(this S&s){s.n++;return s;}template<class S>int operator()(this const S&s,int k){return s.n*k;}};struct E:Crtp{int n=1;int id(){return 42;}};
int run(){B b{1};const B c{2};D d{{3}};b.get()=4;printf("%d %d %d\n",b.v,c.get(),B{5}.get());printf("%d %d %d\n",b.kind(),d.kind(),d.val().w+d.val().v);printf("%d %d %d %d\n",b.sum(),c.sum(1,2),b.over(1),b.over(1l));E e;printf("%d %d\n",e.call(),e[3]);++e;printf("%d %d %d\n",e.n,e.n,e(5));return 0;}
}
namespace p2 {
struct N{int v;N(int v):v(v){printf("+");}N(const N&o):v(o.v){printf("c");}N(N&&o):v(o.v){o.v=-1;printf("m");}~N(){printf("~");}
int by(this N s){return s.v;}N ret(this N s){return s;}int lv(this N&s){return 1;}int lv(this const N&s){return 2;}int lv(this N&&s){return 3;}int lv(this const N&&s){return 4;}
int mix(this N&s,int){return 1;}int mix(long){return 2;}int mix(char){return 3;}static int mix(const char*){return 4;}
int df(this N&s,int k=7,int j=1){return s.v+k+j;}int ne(this N&s)noexcept{return 1;}N&operator=(this N&s,const N&o){s.v=o.v+100;return s;}bool operator==(this const N&a,const N&b){return a.v==b.v;}int operator<=>(this const N&a,const N&b){return a.v-b.v;}N operator-(this const N&a){return N(-a.v);}N operator++(this N&a,int){N r=a;a.v++;return r;}N*operator->(this N&a){return&a;}
struct I{int z=3;int up(this I s,int k){return k?s.up(k-1)+s.z:0;}};};
struct Q:N{using N::N;using N::by;int by(this Q s,int){return 50;}};
struct V{virtual int f(){return 1;}int c(this V&s){return s.f();}int t(this auto&s){return s.f();}};struct W:V{int f()override{return 2;}};
struct L{int i;L*nx=nullptr;template<class S>S&last(this S&s){if(s.nx)return s.nx->last();return s;}decltype(auto)ref(this auto&&s){return(s.i);}auto cp(this auto&&s){return s.i;}};
int side(){printf("S");return 1;}N&obj(N&n){printf("O");return n;}
int run(){N a(1);const N c(2);printf(" %d %d\n",a.by(),c.by());printf(" %d %d %d %d\n",a.lv(),c.lv(),N(1).lv(),static_cast<const N&&>(c).lv());{N r=a.ret();printf(" %d\n",r.v);}printf(" %d\n",static_cast<N&&>(a).by());printf("%d %d %d\n",a.df(),a.df(1),a.df(1,2));printf("%d%d\n",(int)noexcept(a.ne()),(int)noexcept(a.df()));return 0;}
}
namespace p3 {
struct N{int v;N(int v):v(v){printf("+");}N(const N&o):v(o.v){printf("c");}N(N&&o):v(o.v){o.v=-1;printf("m");}~N(){printf("~");}
int by(this N s){return s.v;}N ret(this N s){return s;}int lv(this N&s){return 1;}int lv(this const N&s){return 2;}int lv(this N&&s){return 3;}int lv(this const N&&s){return 4;}
int mix(this N&s,int){return 1;}int mix(long){return 2;}int mix(char){return 3;}static int mix(const char*){return 4;}
int df(this N&s,int k=7,int j=1){return s.v+k+j;}int ne(this N&s)noexcept{return 1;}N&operator=(this N&s,const N&o){s.v=o.v+100;return s;}bool operator==(this const N&a,const N&b){return a.v==b.v;}int operator<=>(this const N&a,const N&b){return a.v-b.v;}N operator-(this const N&a){return N(-a.v);}N operator++(this N&a,int){N r=a;a.v++;return r;}N*operator->(this N&a){return&a;}
struct I{int z=3;int up(this I s,int k){return k?s.up(k-1)+s.z:0;}};};
struct Q:N{using N::N;using N::by;int by(this Q s,int){return 50;}};
struct V{virtual int f(){return 1;}int c(this V&s){return s.f();}int t(this auto&s){return s.f();}};struct W:V{int f()override{return 2;}};
struct L{int i;L*nx=nullptr;template<class S>S&last(this S&s){if(s.nx)return s.nx->last();return s;}decltype(auto)ref(this auto&&s){return(s.i);}auto cp(this auto&&s){return s.i;}};
int side(){printf("S");return 1;}N&obj(N&n){printf("O");return n;}
int run(){N a(1);printf("%d %d %d %d\n",a.mix(1),a.mix(1l),a.mix('a'),a.mix("x"));return 0;}
}
namespace p4 {
struct N{int v;N(int v):v(v){printf("+");}N(const N&o):v(o.v){printf("c");}N(N&&o):v(o.v){o.v=-1;printf("m");}~N(){printf("~");}
int by(this N s){return s.v;}N ret(this N s){return s;}int lv(this N&s){return 1;}int lv(this const N&s){return 2;}int lv(this N&&s){return 3;}int lv(this const N&&s){return 4;}
int mix(this N&s,int){return 1;}int mix(long){return 2;}int mix(char){return 3;}static int mix(const char*){return 4;}
int df(this N&s,int k=7,int j=1){return s.v+k+j;}int ne(this N&s)noexcept{return 1;}N&operator=(this N&s,const N&o){s.v=o.v+100;return s;}bool operator==(this const N&a,const N&b){return a.v==b.v;}int operator<=>(this const N&a,const N&b){return a.v-b.v;}N operator-(this const N&a){return N(-a.v);}N operator++(this N&a,int){N r=a;a.v++;return r;}N*operator->(this N&a){return&a;}
struct I{int z=3;int up(this I s,int k){return k?s.up(k-1)+s.z:0;}};};
struct Q:N{using N::N;using N::by;int by(this Q s,int){return 50;}};
struct V{virtual int f(){return 1;}int c(this V&s){return s.f();}int t(this auto&s){return s.f();}};struct W:V{int f()override{return 2;}};
struct L{int i;L*nx=nullptr;template<class S>S&last(this S&s){if(s.nx)return s.nx->last();return s;}decltype(auto)ref(this auto&&s){return(s.i);}auto cp(this auto&&s){return s.i;}};
int side(){printf("S");return 1;}N&obj(N&n){printf("O");return n;}
int run(){N a(1);const N c(2);a=c;printf("%d %d %d %d\n",a.v,a==c,a!=c,a>c);return 0;}
}
namespace p5 {
struct N{int v;N(int v):v(v){printf("+");}N(const N&o):v(o.v){printf("c");}N(N&&o):v(o.v){o.v=-1;printf("m");}~N(){printf("~");}
int by(this N s){return s.v;}N ret(this N s){return s;}int lv(this N&s){return 1;}int lv(this const N&s){return 2;}int lv(this N&&s){return 3;}int lv(this const N&&s){return 4;}
int mix(this N&s,int){return 1;}int mix(long){return 2;}int mix(char){return 3;}static int mix(const char*){return 4;}
int df(this N&s,int k=7,int j=1){return s.v+k+j;}int ne(this N&s)noexcept{return 1;}N&operator=(this N&s,const N&o){s.v=o.v+100;return s;}bool operator==(this const N&a,const N&b){return a.v==b.v;}int operator<=>(this const N&a,const N&b){return a.v-b.v;}N operator-(this const N&a){return N(-a.v);}N operator++(this N&a,int){N r=a;a.v++;return r;}N*operator->(this N&a){return&a;}
struct I{int z=3;int up(this I s,int k){return k?s.up(k-1)+s.z:0;}};};
struct Q:N{using N::N;using N::by;int by(this Q s,int){return 50;}};
struct V{virtual int f(){return 1;}int c(this V&s){return s.f();}int t(this auto&s){return s.f();}};struct W:V{int f()override{return 2;}};
struct L{int i;L*nx=nullptr;template<class S>S&last(this S&s){if(s.nx)return s.nx->last();return s;}decltype(auto)ref(this auto&&s){return(s.i);}auto cp(this auto&&s){return s.i;}};
int side(){printf("S");return 1;}N&obj(N&n){printf("O");return n;}
int run(){W w;printf("%d %d\n",w.c(),w.t());L l1{1},l2{2,&l1};printf("%d\n",l2.last().i);l1.ref()=8;printf("%d %d %d\n",l1.i,l1.cp(),L{4}.ref());printf("%d\n",N::I{}.up(4));N a(1);N*pp=&a;printf("%d\n",pp->df());printf("%d\n",(*pp).N::df());return 0;}
}
namespace p6 {
struct N{int v;int operator<=>(const N&b)const{return v-b.v;}};struct M{int v;};int operator<=>(M a,M b){return a.v-b.v;}int run(){N a{1},b{2};printf("%d%d%d\n",a<b,a>b,a<=b);M c{3},d{3};printf("%d%d\n",c<d,c>=d);return 0;}
}
int main() { p0::run(); p1::run(); p2::run(); p3::run(); p4::run(); p5::run(); p6::run(); }
