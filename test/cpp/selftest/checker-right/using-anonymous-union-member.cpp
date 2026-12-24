struct A { union { int r; float g; }; int z; }; struct B : private A { using A::r; using A::z; int get() { return r; } }; int main() { B b; b.r = 3; b.z = 1; return b.get() + b.z; }
