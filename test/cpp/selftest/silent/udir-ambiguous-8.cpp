// cpp-lookup-late-2-1225: two different entities of one name through using-directives, [namespace.udir]/6: ambiguous for both compilers; one had been picked
extern "C" int printf(const char*,...);
namespace X{enum{v=1};template<class T>int t=1;}namespace Y{enum{v=2};template<class T>int t=2;}using namespace X;using namespace Y;template<class T>int f(T){return v;}int main(){printf("%d\n",f(1));}
