template <class T> struct A { template <class T> void f(); }; int main() { A<int> a; (void)a; }
