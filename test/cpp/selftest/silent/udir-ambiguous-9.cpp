// cpp-lookup-late-2-1225: two different entities of one name through using-directives, [namespace.udir]/6: ambiguous for both compilers; one had been picked
extern "C" int printf(const char*,...);
namespace X{template<class T>struct V{};}namespace Y{template<class T>struct V{int a[2];};}using namespace X;using namespace Y;int main(){printf("%d\n",(int)sizeof(V<int>));}
