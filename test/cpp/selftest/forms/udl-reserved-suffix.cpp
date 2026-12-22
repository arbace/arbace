// std: gnu++17
// after-tag 268: a literal operator's suffix without a leading _ keeps a space after "" (operator""bar is one token, which clang
// refuses; g++ takes either)
unsigned long long operator"" bar(unsigned long long n) { return n + 1; }
unsigned long long operator""_baz(unsigned long long n) { return n; }
int main() { return operator"" bar(0) - 1 + operator""_baz(0) + (3_baz - 3); }
