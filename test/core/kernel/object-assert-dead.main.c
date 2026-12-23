/* object-assert-dead.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int dead(int);
int main(void) { printf("%d\n", dead(3)); return 0; }
