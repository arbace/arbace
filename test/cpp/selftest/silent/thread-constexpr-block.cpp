// cpp-deleted-move-1224: a block's thread_local constexpr whose initializer is no constant had run in silence
extern "C" int printf(const char *, ...);
int main() { static thread_local constexpr int a = 2147483647 + 1; printf("%d\n", a); }
