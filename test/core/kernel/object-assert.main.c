/* object-assert.c's harness. Arbace's own. */
int printf(const char *, ...);
unsigned ratio(unsigned);
int main(void) { printf("%u %u\n", ratio(5), ratio(150)); return 0; }
