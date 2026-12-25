// cpp-words-2-1224 (ab0c's review, the mutant of words-restrict-read): __restrict below the top told apart by an overload set,
// f(int *__restrict *) beside f(int **), refused by name
extern "C" int printf(const char *, ...);
int f(int *__restrict *p) { return 1; } int f(int **p) { return 2; }
int main() { int x = 0; int *q = &x; printf("%d\n", f(&q)); }
