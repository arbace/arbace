// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> concept Complete = requires { sizeof(T); }; template <class T> int f(T t) { struct L { static_assert(sizeof(T) == 8); T u; }; return L{t}.u; } int main() { return f(0); }
