// cpp-order-hash-1225: a static_assert before the definition of a static data member (the list of definitions was searched by hash, a scope's
// too, which holds itself through its namespaces: a stack overflow)
extern "C" int printf(const char*, ...);
namespace N { struct A { static int z; }; int a = 3; namespace M { using namespace N; int b = 4; } }
static_assert(sizeof(int) == 4, "int");
using namespace N;
struct S { static int k; static const int t[2]; };
template<class T> struct U { static int v; };
int S::k = 5;
const int S::t[2] = {6, 7};
template<> int U<int>::v = 8;
int N::A::z = 9;
int main() { printf("%d %d %d %d %d\n", S::k, S::t[1], U<int>::v, N::A::z, N::M::b); }
