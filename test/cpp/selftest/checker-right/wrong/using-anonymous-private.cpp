struct A { union { int r; float g; }; }; class B : private A { using A::r; }; int main() { B b; b.r = 3; } // error: private member
