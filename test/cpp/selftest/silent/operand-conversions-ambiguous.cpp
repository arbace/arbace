// cpp-owed-3-1225: two conversions to pointers where a condition wants bool, ambiguous for g++ 15.2 and clang++ 23 both
extern "C" int printf(const char *, ...);
struct A2 { operator int *(); operator const char *(); };
A2 a; int main() { printf("%d\n", a ? 1 : 0); }
