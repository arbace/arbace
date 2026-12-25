// cpp-this-param-1224: the names of functions with an explicit object parameter (H in the nested name), g++'s and clang++'s, in templates, members
// of templates, operators and conversions
extern "C" int printf(const char*,...);
namespace n{struct B{int v;int a(this B&s,int k);int a(this const B&s,int k);int by(this B s);int mv(this B&&s);template<class S>int g(this S&&s);template<class S,class...A>int h(this const S&s,A...a);template<int I>int i(this B&s);int au(this auto&s,int k);int operator()(this const B&s,int k);int operator[](this B&s,int k);operator long(this const B&s);B&operator+=(this B&s,int k);};struct D:B{int w;};
template<class T>struct P{T t;int a(this P&s);template<class S>int g(this S&&s);};}
int two();
namespace n{int B::a(this B&s,int k){return s.v+k;}int B::a(this const B&s,int k){return s.v-k;}int B::by(this B s){return ++s.v;}int B::mv(this B&&s){return s.v*2;}template<class S>int B::g(this S&&s){return s.v+(int)sizeof(S);}template<class S,class...A>int B::h(this const S&s,A...a){return (s.v+...+a);}template<int I>int B::i(this B&s){return s.v+I;}int B::au(this auto&s,int k){return s.v*k;}int B::operator()(this const B&s,int k){return s.v+10*k;}int B::operator[](this B&s,int k){return s.v+100*k;}B::operator long(this const B&s){return s.v+1000;}B&B::operator+=(this B&s,int k){s.v+=k;return s;}
template<class T>int P<T>::a(this P&s){return s.t;}template<class T>template<class S>int P<T>::g(this S&&s){return s.t+(int)sizeof(S);}
template struct P<int>;}
using namespace n;
int two(){B b{1};D d{{2},3};const D e{{4},5};P<int>p{6};return b.g()+B{1}.g()+d.g()+e.g()+D{{1},1}.g()+b.h()+d.h(1,'a')+b.i<3>()+b.au(2)+d.au(3)+e.au(4)+p.g()+P<int>{1}.g();}
int main(){B b{1};D d{{2},3};const D e{{4},5};const B c{7};P<int>p{6};
printf("%d %d %d %d %d\n",b.a(1),c.a(1),d.a(1),e.a(1),B{3}.a(1));printf("%d %d %d %d\n",b.by(),c.by(),d.by(),B{5}.mv());printf("%d %d %d %d %d\n",b.g(),B{1}.g(),d.g(),e.g(),D{{1},1}.g());printf("%d %d %d\n",b.h(),d.h(1,'a'),b.i<3>());printf("%d %d %d\n",b.au(2),d.au(3),e.au(4));printf("%d %d %ld\n",c(2),b[2],(long)c);(b+=4)+=5;printf("%d %d %d %d\n",b.v,p.a(),p.g(),P<int>{1}.g());printf("%d\n",two());
int(*f)(B&,int)=&B::a;int(*g)(const B&,int)=&B::a;int(*h)(B)=&B::by;int(*k)(D&)=&B::g<D&>;printf("%d %d %d %d\n",f(b,1),g(b,1),h(b),k(d));}
