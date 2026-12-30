/* object-nested-local.c's harness, with functions of the nested ones' names. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int sum(int), taken(int);
int add(int x) { return 1000 * x; }
int twice(int x) { return 2000 * x; }
int main(void) { printf("%d %d %d %d\n", sum(4), taken(5), add(1), twice(1)); return 0; }
