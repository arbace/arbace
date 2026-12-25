// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
static_assert(false); int main() { }
