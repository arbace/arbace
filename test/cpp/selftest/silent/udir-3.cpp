// cpp-lookup-late-2-1225: names through using-directives: the nearest enclosing namespace, one entity by two ways, a later directive, qualified names
extern "C" int printf(const char*,...);
namespace X{int f(int){return 1;}int v=1;}namespace Y{int f(long){return 2;}int v=2;using namespace X;}namespace Z{using namespace X;}namespace Q{using namespace Z;using namespace X;}int main(){printf("%d %d %d %d %d\n",Y::f(1),Y::v,Z::f(1L),Z::v,Q::v);}
