// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> struct Never { static_assert(sizeof(T) == 99); T k; }; template <class T> struct Out { Never<T> n; }; Out<int> o; int main() { }
