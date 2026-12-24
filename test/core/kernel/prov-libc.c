/* The origins' two counts (prov-origins-1223, doc/core/SPEC.md §38.2; bin/core-kernel prov origins): a program that calls libc and
   another unit, each call one whose width the link decides (ci-call-types-1223's (cv ?yN X)): of equal widths, the conversion taken
   out of the text (puts, strlen, abs), of other widths kept (narrow, which this unit declares unsigned and prov-libc2.c defines as
   a short). Each line's origins' table must count the lists the line reads back with, and the program must build with them. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
unsigned narrow(int k);
static const char *word = "origins";
static int total = 0;
int main(int argc, char **argv) {
  (void)argv;
  puts("a");
  total += (int)strlen(word);
  total += abs(-argc);
  total += narrow(40);
  printf("%d\n", total);
  return total == 40 * 1000 + 8 ? 0 : 1;
}
