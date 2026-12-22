/* C names of characters Rust does not take as C does (doc/core/SPEC.md §15.24): GNU's `$`, C23's letters, one of them written
   as a universal character name too, a letter and cgo's own escape of `$` (U+A7A9). rust-name writes them in ASCII, one-to-one;
   cgo's go-name keeps the letters. A record named by a member `pos$`. Controls names-suffix@chars
   and part-raw. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
static int a$b = 1, a_b = 2, $ = 3;
struct $s { int $x, x$; };
struct dev { struct { int a : 3; int b; } pos$; };
static int f$(int $a, int a$) { return $a * 10 + a$; }
int main(void)
{
  int café = 4, cafe = 5, \u00e8 = 6; caf\u00e9++;
  int aꞩ = 7, a$ = 8; a$++; aꞩ += 10;
  struct $s s = {1, 2}; s.x$++; a$b += a_b; $++;
  printf("%d %d %d %d %d\n", a$b, a_b, $, s.$x, s.x$);
  printf("%d %d %d %d %d %d\n", café, cafe, è, aꞩ, a$, f$(1, 2));
  struct dev d = {{1, 2}}; d.pos$.a++; d.pos$.b += 3; printf("%d %d\n", d.pos$.a, d.pos$.b);
  return 0;
}
