/* c-words-roads-1224: GNU ld's __start_SEC and __stop_SEC of a section whose name is a C identifier, which ci's link places since
   c-words-1224 (test/c/run/sections.c, gcc 15.2's answers). c2r printed the objects with #[link_section] and the bounds as extern
   statics, but the judge's route lowers the crate's LLVM IR to C without the globals' sections (arbace.cpp.lower): the bounds
   bound nothing, and a copy of sections.c printed 55 where ci and gcc give 0. Refused by name now (C2R_FAULT section-bound:
   printed, these pins fail). Arbace's own, EPL-1.0.
   c2r-expect: main c2r-symbol __start_mysec, a section's bound: the judge's route lays out no section of the crate's
   c2r-refused: c2r-symbol */
#include <stdio.h>
__attribute__ ((section ("mysec"), used)) static int i1 = 1;
__attribute__ ((section ("mysec"), used)) static int i2 = 2;
extern int __start_mysec[], __stop_mysec[];
int main (void)
{
  int s = 0;
  for (int *p = __start_mysec; p < __stop_mysec; p++) s += *p;
  if (s != 3 || __stop_mysec - __start_mysec != 2) printf ("c2r-section-bounds: %d\n", s);
  return s != 3;
}
