// cpp-lookup-late-2-1225: two different entities of one name through using-directives, [namespace.udir]/6: ambiguous for both compilers; one had been picked
extern "C" int printf(const char*,...);
namespace X{struct s{};}namespace Y{struct s{int a;};}using namespace X;using namespace Y;int main(){printf("%d\n",(int)sizeof(s));}
