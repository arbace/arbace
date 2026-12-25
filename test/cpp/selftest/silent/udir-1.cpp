// cpp-lookup-late-2-1225: names through using-directives: the nearest enclosing namespace, one entity by two ways, a later directive, qualified names
extern "C" int printf(const char*,...);
int v=1;namespace X{int v=2;}namespace A{int v=3;int f(){using namespace X;return v;}}int g(){return v;}using namespace X;struct S{int v=4;int h(){using namespace X;return v;}};namespace B{int v=5;using namespace X;int k(){return v;}}int main(){int v=6;using namespace X;printf("%d %d %d %d %d\n",A::f(),g(),S().h(),B::k(),v);}
