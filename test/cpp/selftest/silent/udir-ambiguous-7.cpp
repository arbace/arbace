// cpp-lookup-late-2-1225: two different entities of one name through using-directives, [namespace.udir]/6: ambiguous for both compilers; one had been picked
extern "C" int printf(const char*,...);
namespace P{int z=1;namespace R{int z=2;}using namespace R;int f(){return z;}}int main(){printf("%d\n",P::f());}
