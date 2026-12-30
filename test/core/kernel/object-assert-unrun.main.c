/* object-assert-unrun.c's harness: each function's number. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int quiet(int), nested(int), beside(int);
int main(void) { for (int n = 4; n; n--) printf("%d %d %d\n", quiet(n), nested(n), beside(n)); return 0; }
