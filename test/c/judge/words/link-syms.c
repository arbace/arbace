/* c-words-1224 (adfca's link-syms.c; gcc 15.2's answer "1 1 1"): the symbols GNU ld's default script defines, which ci's link left at
   address 0 without a word: etext above main, end above every static, __executable_start below main, edata and __bss_start not 0.
   Checks itself. */
extern char etext[], _etext[], __etext[], edata[], _edata[], end[], _end[], __bss_start[], __executable_start[];
int z = 1;
static int s;
int main (void)
{
  int bad = 0;
  if (etext == 0 || _etext == 0 || __etext == 0) bad |= 1;
  if (!((char *) &z < end) || !((char *) &s < _end)) bad |= 2;
  if (!((char *) main < etext)) bad |= 4;
  if (!(__executable_start <= (char *) main)) bad |= 8;
  if (edata == 0 || _edata == 0 || __bss_start == 0) bad |= 16;
  return bad;
}
