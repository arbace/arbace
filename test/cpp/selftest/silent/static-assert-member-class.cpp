// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> concept Complete = requires { sizeof(T); }; template <class T> struct S { T t; struct N { static_assert(sizeof(T) == 8); T u; }; }; int main() { S<int>::N q{0}; return q.u; }
