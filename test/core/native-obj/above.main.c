/* Our own writing: above.c's other side. */
#include <stdio.h>
#include <string.h>
static const void *last; static const char *who;
void own(const char *s, const void *p) { last = p; who = s; }
void note(const char *s, const void *p) { printf("%s %d\n", s, p == last && !strcmp(s, who)); }
int a(int), b(int), c(int), d(int), e(int);
int main(void) { int s = a(1); s += b(2); s += c(3); printf("%d %d\n", d(4), e(5)); printf("%d\n", s); return 0; }
