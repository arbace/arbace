// cpp-lookup-late-2-1225: two different entities of one name through using-directives, [namespace.udir]/6: ambiguous for both compilers; one had been picked
extern "C" int printf(const char*,...);
namespace X{int v(int){return 1;}}namespace Y{int v=2;}int main(){using namespace X;using namespace Y;printf("%d\n",v(1));}
