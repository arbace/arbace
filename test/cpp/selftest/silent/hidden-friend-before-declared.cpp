// cpp-hidden-friend-1225: n declares h after its use, ordinary lookup does not find the friend's declaration before; it had been called
namespace n { struct A { friend int g(A) { return 1; } template <class T> friend int t(T) { return 2; } friend int h(A); }; }
int main() { n::A a; int x = n::h(a); }
namespace n { int h(A) { return 3; } }
