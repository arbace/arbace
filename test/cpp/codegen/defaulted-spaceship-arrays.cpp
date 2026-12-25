#include <compare>
extern "C" int printf(const char*,...);
struct B{int v;std::weak_ordering operator<=>(const B&o)const{printf("b%d%d ",v,o.v);return v<=>o.v;}bool operator==(const B&)const=default;};
struct Q{int a[2][2];char c;auto operator<=>(const Q&)const=default;};struct W{int k[2];B b[3];auto operator<=>(const W&)const=default;};struct F{float f[2];auto operator<=>(const F&)const=default;};struct O{int a[3];std::strong_ordering operator<=>(const O&)const=default;};
constexpr O o1{1,2,3},o2{1,3,0};static_assert(o1<o2&&o1!=o2&&(o1<=>o1)==0);
template<class T>int c(T t){return t<0?-1:t>0?1:t==0?0:9;}
int main(){Q a{{{1,2},{3,4}},'x'},b{{{1,3},{2,4}},'x'},d{{{1,2},{4,0}},'a'};printf("%d%d%d%d %d%d\n",c(a<=>b),c(b<=>d),c(a<=>d),c(a<=>a),a==a,a==b);W u{{1,2},{{3},{4},{5}}},v{{1,2},{{3},{6},{1}}};printf("%d\n",c(u<=>v));printf("%d\n",c(v<=>u));printf("%d\n",u==u);F f{1,2},g{1,0.0f/0.0f};printf("%d%d\n",c(f<=>f),c(f<=>g));printf("%d%d\n",o1<o2,o2<=o1);}
