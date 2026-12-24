// two member functions that differ in their trailing requires-clause alone are two functions, not one redeclared
// ([basic.scope.scope]/4.3), and the constrained one is the better ([over.match.best.general]/2.6): C<int>'s a++ the second
#include <cstdio>
template <class T> struct C {
  int v = 0;
  void operator++(int) { v = 1; }
  C operator++(int) requires (sizeof(T) == 4) { v = 2; return *this; }
  int f() const { return 1; }
  int f() const requires (sizeof(T) == 4) { return 2; }
};
int main() {
  C<int> a; C<char> b;
  a++; b++;
  std::printf("%d %d %d %d %d\n", a.v, b.v, (int)sizeof(a++), a.f(), b.f());
}
