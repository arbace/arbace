template<auto X> struct A { static const int id = 1; }; template<int X> struct A<X> { static const int id = 0; }; int main() { return A<3>::id; }
