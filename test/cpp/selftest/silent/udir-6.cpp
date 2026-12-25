// cpp-lookup-late-2-1225: names through using-directives: the nearest enclosing namespace, one entity by two ways, a later directive, qualified names
extern "C" int printf(const char*,...);
namespace X{struct T{int a;};int T2;typedef T U;}namespace Y{typedef X::T U;struct T2{};int g(X::T){return 1;}}using namespace X;using namespace Y;namespace W=X;template<class T>int q(T t){return g(t)+sizeof(U);}int main(){U u{1};printf("%d %d\n",q(u),(int)sizeof(W::U));}
