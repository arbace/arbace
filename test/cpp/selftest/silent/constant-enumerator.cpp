// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...);
enum E { e = 2147483647 + 1 }; int main() { return e; }
