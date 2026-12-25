// cpp-implicit-three-1225, refused by g++ 15.2 and clang++ 23: the implicit move assignment too
struct D; struct B { virtual B &operator=(D &&) { return *this; } B &operator=(const B &) = default; }; struct N { N &operator=(const N &) { return *this; } N &operator=(N &&) = delete; }; struct D : B { N n; }; int main() { D d; }
