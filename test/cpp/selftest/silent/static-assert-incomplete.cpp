// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
struct M { static_assert(sizeof(M) == 4); int x; }; int main() { return M{0}.x; }
