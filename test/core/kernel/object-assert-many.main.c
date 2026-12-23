/* object-assert-many.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int many(int, int, int, int, int);
int main(void) { printf("%d\n", many(1, 2, 3, 4, 5)); return 0; }
