// cpp-deleted-move-1224: the address of a thread's object is no constant ([expr.const]/13), had been taken
extern "C" int printf(const char *, ...);
thread_local int t = 4;
constexpr int *p = &t;
int main() { printf("%d\n", *p); }
