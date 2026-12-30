/* Our own writing: product.c's other side. */
#include <stdio.h>
typedef unsigned long ul; int over(ul, long, ul *), signed_over(ul, long, long *), narrow(ul, long, int *), by_int(ul, int, ul *), same(ul, ul, ul *), wide(ul, long, __int128 *), widest(__int128, unsigned __int128, __int128 *), sums(ul, long, ul *);
int main(void)
{
  static const ul v[] = { 0, 1, 2, 3, 10, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000001, 0x7fffffffffffffff, 0x8000000000000000, 0x8000000000000001, 0xfffffffffffffffe, 0xffffffffffffffff, 0x123456789abcdef0 };
  ul s = 7; int hits = 0;
#define TAKE(e) do { int q = (e); hits += q; s = (s ^ q) * 1099511628211ul; } while (0)
#define ADD(x) (s = (s ^ (ul)(x)) * 1099511628211ul)
  for (int i = 0; i < 15; i++) for (int j = 0; j < 15; j++) {
    ul a = v[i], b = v[j], r; long l; int n; __int128 w;
    TAKE(over(a, b, &r)); ADD(r); TAKE(signed_over(a, b, &l)); ADD(l); TAKE(narrow(a, b, &n)); ADD(n); TAKE(by_int(a, b, &r)); ADD(r); TAKE(same(a, b, &r)); ADD(r);
    TAKE(wide(a, b, &w)); ADD(w); ADD(w >> 64); __int128 x = (__int128)a << 64 | v[(i * 7 + j) % 15]; TAKE(widest(x >> (j * 9), (unsigned __int128)b << (i * 8) | a, &w)); ADD(w); ADD(w >> 64); TAKE(sums(a, b, &r)); ADD(r);
    if (j == 14) printf("%d %lx\n", hits, s);
  }
  return 0;
}
