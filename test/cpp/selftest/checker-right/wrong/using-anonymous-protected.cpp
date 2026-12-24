struct A { protected: union { int r; float g; }; }; struct B : private A { protected: using A::r; }; int main() { B b; b.r = 3; } // error: protected member
