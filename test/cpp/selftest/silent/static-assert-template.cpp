// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
template <class T> int f(T) { static_assert(sizeof(T) == 3); return 1; } int main() { return f(2); }
