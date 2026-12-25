// cpp-deleted-move-1224: a namespace-scope thread_local constexpr whose initializer is no constant had run in silence
extern "C" int printf(const char *, ...);
int f() { return 3; }
thread_local constexpr int a = f();
int main() { printf("%d\n", a); }
