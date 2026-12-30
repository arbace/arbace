#include <stdio.h>
#include <stdarg.h>
int sum (int, ...), vtext (char *, const char *, va_list), text (char *, const char *, ...), uses (char *, int, short);
static int through (char *b, const char *f, ...) { va_list l; va_start (l, f); int n = vtext (b, f, l); va_end (l); return n; }
int main (void)
{
	char b[200];
	printf ("%d %d\n", sum (0), sum (5, 1, -2, 3, 4, 100)); printf ("%d ", uses (b, -77, 'c')); printf ("%s\n", b);
	printf ("%d ", text (b, "[%s %d]", "a", 7)); printf ("%s\n", b); printf ("%d ", through (b, "%q %d", 1ULL << 40, 5)); printf ("%s\n", b);
	return 0;
}
