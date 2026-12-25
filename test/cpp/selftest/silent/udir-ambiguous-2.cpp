// cpp-lookup-late-2-1225: two different entities of one name through using-directives, [namespace.udir]/6: ambiguous for both compilers; one had been picked
extern "C" int printf(const char*,...);
int v=1;namespace X{int v=2;}int main(){using namespace X;printf("%d\n",v);}
