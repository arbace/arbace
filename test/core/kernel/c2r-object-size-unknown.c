/* c-words-roads-1224: __builtin_object_size of an operand whose object neither gcc -O0 nor ci's builder knows: a member's array
   or a member through a loaded pointer (`sp->a`, FORTIFY's shape, `&sp->b`), an element of a loaded pointer (`&gp[3]`), an
   element at a varying index or a varying offset of a known array (`&ga[n]`, `ga + n`). Their answer is the unknown, and c2r
   prints it (os-folded!'s os-unknown?), where before c-words-roads-1224's last commit it refused each as not yet. The dynamic
   one's unknown is gcc's and ci's (since c-words-1224's 79d071fad7): (size_t)-1 for types 0 and 1, 0 for 2 and 3, where c2r
   printed -1 for every type (C2R_FAULT dyn-unknown: -1 again, its run differs). An operand with a side effect (`(k++, ga)`,
   `&ga[k++]`, `({ k++; ga; })`, `ga + (k = 2)`) is the unknown and nothing evaluated, gcc 15.2's answers (main, 2026-12-24) and
   ci's since c-words-1224's 90c31e87da; c2r called each not yet before (C2R_FAULT objsize-effect: again). C2R_FAULT
   objsize-narrow: the narrower refusal again, not yet, the run pin fails. Checks itself. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
struct s { char a[8]; int b; } g, *sp = &g;
char ga[16], *gp = ga;
#define M ((unsigned long) -1)
int main (int argc, char **argv)
{
  int n = argc + 2, bad = 0;
  (void) argv;
  if (__builtin_object_size (sp->a, 1) != M || __builtin_object_size (sp->a, 3) != 0) bad |= 1;
  if (__builtin_object_size (&sp->b, 0) != M) bad |= 2;
  if (__builtin_object_size (&gp[3], 0) != M || __builtin_object_size (gp + 2, 2) != 0) bad |= 4;
  if (__builtin_object_size (&ga[n], 0) != M || __builtin_object_size (&ga[n], 1) != M) bad |= 8;
  if (__builtin_object_size (ga + n, 0) != M || __builtin_object_size (ga + n, 2) != 0) bad |= 16;
  if (__builtin_dynamic_object_size (gp, 2) != 0 || __builtin_dynamic_object_size (sp->a, 3) != 0) bad |= 32;
  if (__builtin_dynamic_object_size (gp, 0) != M || __builtin_dynamic_object_size (&gp[1], 1) != M) bad |= 64;
  int k = n;
  if (__builtin_object_size ((k++, ga), 0) != M || __builtin_object_size (&ga[k++], 2) != 0
      || __builtin_object_size (({ k++; ga; }), 0) != M || __builtin_dynamic_object_size (ga + (k = 2), 3) != 0 || k != n)
    bad |= 128;
  if (bad) printf ("c2r-object-size-unknown: %d\n", bad);
  return bad;
}
