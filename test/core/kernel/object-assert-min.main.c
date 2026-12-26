/* object-assert-min.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
long long reach(long long, long long);
int main(void) { printf("%lld %lld %lld\n", reach(1, 2), reach(0x200000007LL, 3), reach(5, 0x300000000LL)); return 0; }
