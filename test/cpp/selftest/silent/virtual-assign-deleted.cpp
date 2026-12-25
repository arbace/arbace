// cpp-implicit-three-1225, refused by g++ 15.2 and clang++ 23: an implicit assignment deleted for a member overrides a function that is not ([class.virtual]/16)
struct D; struct B { virtual B &operator=(const D &); }; struct N { N &operator=(const N &) = delete; }; struct D : B { N n; }; int main() { }
