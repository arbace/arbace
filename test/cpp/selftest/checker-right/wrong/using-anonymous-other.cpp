struct A { union { int r; float g; }; }; struct B : private A { using A::r; }; int main() { B b; b.g = 3; } // error: inaccessible base
