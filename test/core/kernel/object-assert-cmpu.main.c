/* object-assert-cmpu.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int cmpu(int);
int main(void) { printf("%d\n", cmpu(3)); return 0; }
