// cpp-deleted-move-1224: constinit thread_local, refused before and after
extern "C" int printf(const char *, ...);
int f() { return 3; }
constinit thread_local int a = f();
int main() { printf("%d\n", a); }
