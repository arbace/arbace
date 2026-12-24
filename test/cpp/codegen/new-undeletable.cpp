extern "C" int printf(const char *, ...); extern "C" void *malloc(unsigned long); extern "C" void free(void *);
// outside a requirement what g++ 15.2 builds is built
class N5 { ~N5() {} public: int v = 5; };
struct N6 { ~N6() = delete; int v = 6; };
struct N7 { void operator delete(void *) = delete; int v = 7; };
class N4 { void operator delete[](void *p) { free(p); } public: int v = 4; };
struct V { virtual ~V() {} int v = 8; };
template <class T> int one() { T *p = new T; return p->v; }
int main() { printf("%d %d %d %d %d \n", one<N5>(), one<N6>(), one<N4>(), one<N7>(), one<V>()); }
