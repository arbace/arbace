// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
int v = 3; static_assert(v == 3); int main() { }
