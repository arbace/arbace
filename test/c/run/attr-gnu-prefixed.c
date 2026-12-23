/* ci-run verdict: exit 0. Item 226's fix round (F4): C23's spellings of GNU's attributes, gnu:: and __gnu__:: (the name with or
   without its underscores), each a constructor, the priority's argument read under either prefix: 111, as gcc 15.2 prints. */
#include <stdio.h>
static int n;
[[gnu::constructor]] void f (void) { n += 1; }
[[__gnu__::__constructor__]] void g (void) { n += 10; }
[[gnu::constructor (200)]] void h (void) { n += 100; }
static int order;
[[__gnu__::constructor (150)]] void k (void) { order = order * 10 + 1; }
[[gnu::constructor (160)]] void m (void) { order = order * 10 + 2; }
int main (void) { printf ("%d %d\n", n, order); return !(n == 111 && order == 12); }
