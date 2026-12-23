/* object-assert-min.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
unsigned long long gap_end(unsigned long long, unsigned long long);
int main(void) { printf("%llx %llx %llx\n", gap_end(1, 2), gap_end(0x200000000ULL, 3), gap_end(5, 0x300000000ULL)); return 0; }
