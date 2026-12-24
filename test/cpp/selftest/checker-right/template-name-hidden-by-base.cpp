struct A { typedef char T; int k; }; template <class T> struct B : A { T u; }; int main() { return sizeof(B<long>::u) - 1; }
