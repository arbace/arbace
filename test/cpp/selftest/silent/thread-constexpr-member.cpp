// cpp-deleted-move-1224: a class's static thread_local constexpr member whose initializer is no constant
extern "C" int printf(const char *, ...);
struct S { static thread_local constexpr int a = 2147483647 + 1; };
int main() { printf("%d\n", S::a); }
