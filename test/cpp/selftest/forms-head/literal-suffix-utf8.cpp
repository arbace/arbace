// std: gnu++20
// queue 872: literal suffixes outside ASCII, which the parser does not read back (item 239): text
// text: {:udl 4}
constexpr int operator"" _σ (const char *, unsigned long n) { return (int) n; }
constexpr int operator"" _k (const char *, unsigned long n) { return (int) n; }
constexpr int operator"" _é (unsigned long long n) { return (int) n + 1; }
int main () { return ("abc"_σ != 3) + 2 * ("abc"_k != 3) + 4 * (5_é != 6); }
