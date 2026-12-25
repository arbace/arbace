// cpp-implicit-three-1225, refused by g++ 15.2 and clang++ 23: one that is not deleted overrides a deleted function
struct D; struct B { virtual B &operator=(const D &) = delete; B &operator=(const B &) = default; }; struct D : B { int n; }; int main() { D d; }
