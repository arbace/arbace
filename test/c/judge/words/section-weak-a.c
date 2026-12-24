/* c-words-1224 (adfca's s9a and s9b; gcc 15.2 and GNU ld's answer "5: 1 2 7 100 6" and "101"): a weak definition in a section that
   another unit's strong one overrides keeps its bytes in its own file's section, under no name, and each file's objects are in the
   file's place; ci's section was 4 objects, the strong one in the weak one's place. With section-weak-b.c. Checks itself. */
#define S(n) __attribute__ ((section (n)))
extern int __start_ov[], __stop_ov[];
__attribute__ ((weak)) S ("ov") int w1 = 1;
S ("ov") int w2 = 2;
S ("ov") int t1 = 7;
int other (void);
int main (void)
{
  int want[] = { 1, 2, 7, 100, 6 }, bad = 0;
  if (__stop_ov - __start_ov != 5) return 1;
  for (int i = 0; i < 5; i++)
    if (__start_ov[i] != want[i]) bad |= 2;
  if (w1 != 100 || other () != 101) bad |= 4;
  return bad;
}
