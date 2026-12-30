/* kernel-1226: -fshort-wchar: wchar_t is unsigned short: its macros, L constants and strings (UTF-16), in #if too.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef __WCHAR_TYPE__ wide; /* (musl's wchar_t is int whatever the option) */
#if L'\xffff' < 0 || L'\xffff' - 65536 >= 0
#define SIGNS 1
#else
#define SIGNS 0
#endif
static const wide text[] = L"a\u00e9\u20ac" "\U0001f600";
static wide *kept = L"kept";
static wide room[6] = { L"in" };
int main (void)
{
  int i;
  printf ("%d %d %d %d\n", (int) sizeof (wide), (int) __SIZEOF_WCHAR_T__, __WCHAR_WIDTH__, (wide) -1 > 0);
  for (i = 0; i < (int) (sizeof text / sizeof *text); i++) printf ("%x ", (unsigned) text[i]);
  printf ("\n%d %x %x %x\n", SIGNS, (unsigned) L'\xffff', (unsigned) L'\u20ac', (unsigned) __WCHAR_MAX__);
  printf ("%d %d %d\n", (int) sizeof L"four", kept[3] == L't', room[1] + room[2] == L'n');
  return 0;
}
