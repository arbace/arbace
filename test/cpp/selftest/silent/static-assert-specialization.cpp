// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> struct S { static_assert(sizeof(T) == 3); }; S<int> s; int main() { }
