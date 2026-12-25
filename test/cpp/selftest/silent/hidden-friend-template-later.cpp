extern "C" int printf(const char *, ...);
// cpp-hidden-friend-1225: a friend template declared by its namespace after the use: ordinary lookup before it finds the outer one
template <class T> int g(T) { return 11; }
namespace n { struct A { template <class T> friend int g(T *) { return 22; } }; int early() { int i; return g(&i); } template <class T> int g(T *); int late() { int i; return g(&i); } }
int main() { printf("%d %d\n", n::early(), n::late()); }
