// cpp-enum-bool-2-1224: an array designator whose index is no integer literal (GNU's; g++ 15.2 "sorry, unimplemented", clang++ takes it) had left its
// element where it is written, so d[2] was 0: refused by name.
extern "C" int printf(const char *, ...);
constexpr int k = 2;
int main() { int d[4] = {[k] = 3}; printf("%d\n", d[2]); }
