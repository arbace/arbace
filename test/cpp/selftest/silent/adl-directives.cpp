// cpp-lookup-late-2-1225: argument-dependent lookup ignores the using-directives of an associated namespace
extern "C" int printf(const char*,...);
namespace M{struct Q{};int q2(...){return 6;}template<class T>int t(T){return 1;}int operator+(Q,int){return 1;}}
namespace N{using namespace M;struct D:Q{};int q2(D,int=0){return 7;}namespace{int an(D){return 3;}}inline namespace I{struct Z{};int zz(D){return 8;}}int yy(Z){return 9;}}
int an(...){return 4;}int t(...){return 5;}template<class T>int g(T d){return t(d);}
namespace R{using M::q2;struct E{};}
int main(){N::D d;printf("%d %d %d %d %d %d\n",q2(d),an(d),t(d)*10+g(d),zz(d),yy(N::Z()),q2(R::E()));}
