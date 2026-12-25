// cpp-implicit-three-1225, refused by g++ 15.2 and clang++ 23: the overridden function returns no reference to the class or a base of it ([class.virtual]/8)
struct D; struct B { virtual int operator=(const D &) { return 1; } B &operator=(const B &) = default; }; struct D : B { int n; }; int main() { D d; }
