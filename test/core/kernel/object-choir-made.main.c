// The harness of object-choir-made.c.
#include <stdio.h>
void choir_sung(unsigned int singers, unsigned int first);
void organ_played(unsigned char pipes, unsigned int first);
void band_played(unsigned int horns, unsigned int first);
void guests_sung(unsigned int horns, unsigned int drummers);
void children_sung(unsigned int singers);
void hired_sung(unsigned int singers, unsigned int children);

static _Alignas(16) char stage[512];
void *seats(unsigned long bytes) { return bytes <= sizeof(stage) ? stage : 0; }
void told(const char *what, long all, long part) { printf("%s: %ld %ld\n", what, all, part); }
void covers(const char *what, unsigned long all, unsigned long part, unsigned long there)
{
	printf("%s: %s\n", what, all >= there && part >= there ? "covered" : "too few");
}

int main(void)
{
	choir_sung(12, 0);
	choir_sung(12, 5);
	choir_sung(41, 0);
	organ_played(10, 0);
	organ_played(10, 3);
	organ_played(0, 0);
	organ_played(200, 0);
	band_played(9, 0);
	band_played(9, 4);
	band_played(0, 0);
	band_played(300, 0);
	guests_sung(9, 0);
	guests_sung(9, 6);
	children_sung(20);
	children_sung(31);
	hired_sung(8, 3);
	hired_sung(2, 3);
	return 0;
}
