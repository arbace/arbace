// std: gnu++23
// after-tag 222/233 (clang's size_t-literal.cpp): C++23's `uz` and `z` literals are (lit __size_t 10) and (lit __signed_size_t 7),
// and the printer's suffixes had neither ("a literal: (lit __size_t 10)")
auto l = 10uz;
auto m = 7z;
auto n = 18446744073709551615uz;
int main() { return int(l - 10uz) + int(m - 7z) + int(n + 1uz); }
