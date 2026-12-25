template <class T> struct A { using T = int; }; int main() { A<int> a; (void)a; }
