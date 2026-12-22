// std: c++98
// after-tag 269: C11's _Static_assert keeps its spelling (static_assert is C++11's: under C++98 clang refused the print); clang takes
// it in every C++ standard, g++ in C alone
_Static_assert(sizeof(int) >= 2, "int");
struct S { _Static_assert(1, "member"); int k; };
int main() { _Static_assert(1, "block"); return 0; }
