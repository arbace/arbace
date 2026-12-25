// cpp-ref-cast-1224: std::invoke and std::mem_fn of a member through std::ref, whose reference libstdc++ takes by a static_cast (__invfwd)
#include <cstdio>
#include <functional>
struct M{int v;int h(int x,int y){return v+=x*y;}int g()const{return v;}};
int main(){M m{7};std::printf("%d\n",std::invoke(&M::h,std::ref(m),1,1));std::printf("%d\n",m.v);std::printf("%d\n",std::invoke(&M::h,std::ref(m),2,2));std::printf("%d %d %d\n",m.v,std::invoke(&M::g,std::cref(m)),std::invoke(&M::v,std::ref(m)));std::invoke(&M::v,std::ref(m))=5;std::printf("%d\n",m.v);std::reference_wrapper<M> r=m;static_cast<M&>(r).v++;std::printf("%d %d\n",m.v,std::mem_fn(&M::g)(r));}
