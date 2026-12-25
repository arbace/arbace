// cpp-hidden-friend-1225: only a friend declaration declares g, no qualified name finds it; it had been called
namespace n { struct A { friend int g(A) { return 1; } template <class T> friend int t(T) { return 2; } friend int h(A); }; }
int main() { n::A a; int x = n::g(a); }
namespace n { int h(A) { return 3; } }
