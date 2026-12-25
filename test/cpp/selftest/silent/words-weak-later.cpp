// cpp-words-2-1224 (ab0c's w2): weak on a later declaration of the variable is the variable's (12bca87c7f had written the global
// external: 0); queued for g++
extern "C" int printf(const char *, ...); extern int ew; extern int ew __attribute__((weak)); int main() { printf("%d\n", &ew == nullptr); }
