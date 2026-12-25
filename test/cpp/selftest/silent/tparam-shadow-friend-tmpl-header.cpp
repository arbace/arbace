template <class T> struct A { template <class T> friend void h(T); }; int main() { A<int> a; (void)a; }
