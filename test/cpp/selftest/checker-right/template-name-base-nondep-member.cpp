struct A { int T; }; template <class T> struct B : A { }; int main() { return B<int>().T * 0; }
