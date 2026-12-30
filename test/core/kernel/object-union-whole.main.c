// The harness of object-union-whole.c.
#include <stdio.h>
union card { char text[20]; long codes[5]; };
int holiday(int kind);
int journey(int kind);
int birthday(int kind);
int answer(int kind);

void written(union card *v, int kind)
{
	for (int i = 0; i < 5; i++)
		v->codes[i] = 0x01020304L * (kind + 1) + i;
}
void told(const char *what, int kind, long part) { printf("%s, kind %d: %ld\n", what, kind, part); }
void covers(const char *what, unsigned long part, unsigned long there)
{
	printf("%s: %s\n", what, part >= there ? "covered" : "too few");
}

int main(void)
{
	for (int kind = 0; kind < 4; kind++)
		printf("%d %d %d %d\n", holiday(kind), journey(kind), birthday(kind), answer(kind));
	return 0;
}
