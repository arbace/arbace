template <class T> struct B { B(T) { } struct C { C(T) { } }; }; int main() { B<int> b(1); B<int>::C c(1); }
