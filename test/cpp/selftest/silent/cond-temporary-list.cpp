// cpp-cond-temporary-1224: a braced list's array in an arm of ?:; clang++ 23's output
#include <initializer_list>
extern "C" int printf(const char*,...);
struct T{int t;T(int k):t(k){printf("+%d",k);}T(const T&o):t(o.t){printf("c");}~T(){printf("-%d",t);t=0;}};
int sum(std::initializer_list<T> l){int s=0;for(auto&x:l)s+=x.t;return s;}
struct Ag{const T&r;};struct I{std::initializer_list<T> l;};
int main(int n,char**){for(int i=0;i<2;i++){int s=i?sum({1,2}):0;printf("[%d]\n",s);}for(int i=0;i<2;i++){I v=i?I{{3,4}}:I{{5}};printf("[%d]\n",v.l.begin()->t);}for(int i=0;i<2;i++){const I&v=i?static_cast<const I&>(I{{6,7}}):static_cast<const I&>(I{{8}});printf("[%d]\n",v.l.begin()->t);}for(int i=0;i<2;i++){std::initializer_list<T> l=i?std::initializer_list<T>{9}:std::initializer_list<T>{10,11};printf("[%d]\n",(int)l.size());}}
