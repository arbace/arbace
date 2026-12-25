// cpp-implicit-three-1225: `throw (h);` moves as `throw h;` does, the id-expression possibly parenthesized ([class.copy.elision]/3): clang++ 23's output; g++ 15.2 copies
extern "C" int printf(const char *, ...); extern "C" [[noreturn]] void exit(int);
struct H { H() {} H(const H &) { printf("copy\n"); exit(0); } H(H &&) { printf("move\n"); exit(0); } };
int main() { H h; throw (h); }
