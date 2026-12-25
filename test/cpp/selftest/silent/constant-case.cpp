// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...);
int main(int c, char **) { switch (c) { case 2147483647 + 1: return 1; } }
