/* object-sites-answer.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int run_on(int);
int main(void) { printf("%d\n", run_on(1)); return 0; }
