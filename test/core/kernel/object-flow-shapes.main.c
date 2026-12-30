/* object-flow-shapes.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int a1f(int k);
int a2f(int k);
int a3f(int k);
int a4f(int k);
int b4f(int k);
int b5f(int k);
int b6f(int k);
int b7f(int n);
int b8f(int n);
int b9f(int n);
int c1f(unsigned char n);
int c2f(long n);
int c3f(unsigned n);
int c6f(int n);
int c7f(int n);
int d1(int a);
int d2(int a);
int d3(void);
int d4(int x);
int d5(int x);
int d6(int x);
static int n; int tick(int k) { n = (n * 13 + k) % 1000003; return k; }
void die(int a) { printf("die %d\n", a); exit(1); }
#define P(e) do { long r_ = (long)(e); printf(#e " %ld %d\n", r_, n); } while (0)
int main(void)
{
 P(a1f(1)); P(a1f(2)); P(a1f(3)); P(a2f(1)); P(a2f(9)); P(a3f(4)); P(a4f(1)); P(b4f(3)); P(b5f(1)); P(b5f(2)); P(b6f(3)); P(b7f(9)); P(b8f(0)); P(b8f(1)); P(b8f(2)); P(b8f(3)); P(b9f(1)); P(b9f(4)); P(b9f(5)); P(c1f(255)); P(c1f(127)); P(c1f(128)); P(c1f(1)); P(c2f(0x100000000L)); P(c2f(0)); P(c2f(0xffffffffL)); P(c2f(-1)); P(c3f(-1)); P(c3f(5)); P(c6f(0)); P(c6f(1)); P(c7f(2));
 P(d1(0)); P(d1(3)); P(d2(4)); P(d3()); P(d4(1)); P(d5(3)); P(d6(3));
 return 0;
}
