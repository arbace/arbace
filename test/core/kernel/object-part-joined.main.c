// The harness of object-part-joined.c: so many letters go in where the size has room for them; the size is told where letters is -1.
#include <stdio.h>
#include <string.h>
struct label { char from[8]; char to[20]; struct { int stamps; char text[12]; } side[4]; };
void label_turned(int turn, int letters);
void label_picked(int turn, int letters);
void label_sided(void);

static char paper[sizeof(struct label)];
void inked(struct label *l)
{
	for (unsigned i = 0; i < sizeof(paper); i++)
		paper[i] = 'a' + i % 26;
	memcpy(l, paper, sizeof(*l));
}
void glued(const char *what, const char *at, long left, int letters)
{
	/* (one number for gcc and c2r) */
	if (letters < 0)
		printf("%s: %.4s, %ld left\n", what, at, left);
	else
		printf("%s: %.*s %s\n", what, letters, at, (unsigned long)left >= (unsigned long)letters ? "goes in" : "is held");
}

int main(void)
{
	/* (twelve letters are more than the shorter member holds, and the longer has room for them) */
	for (int letters = 2; letters <= 12; letters += 5) {
		label_turned(1, letters);
		label_turned(2, letters);
		label_picked(5, letters);
		label_picked(0, letters);
	}
	label_sided();
	return 0;
}
