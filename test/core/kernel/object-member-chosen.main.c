// The harness of object-member-chosen.c: each kind is asked for, and one that there isn't.
#include <stdio.h>
struct wardrobe {
	int doors;
	char hats[12];
	union {
		struct { char socks[20]; char ties[7]; } summer;
		struct { int moths; char scarves[48]; } winter;
	} season;
	char shoes[30];
};
struct hall { int lamps; union { char coats[24]; char jackets[16]; } rail; int mat; };
struct house { int rooms; struct wardrobe *wardrobe; };
void compartment_filled(struct wardrobe *w, int kind, unsigned int used);
void house_searched(struct house *h, int kind, unsigned int used);
void wardrobe_built(int kind, unsigned int used);
void coat_hung(struct hall *h, int kind, unsigned int hung);

static _Alignas(16) char timber[256];
void *carpenter(unsigned long bytes) { return bytes <= sizeof(timber) ? timber : 0; }
void told(const char *what, int kind, long part) { printf("%s, kind %d: %ld\n", what, kind, part); }
void covers(const char *what, unsigned long part, unsigned long there)
{
	printf("%s: %s\n", what, part >= there ? "covered" : "too few");
}

int main(void)
{
	static struct wardrobe wardrobe;
	static struct hall hall;
	struct house house = { 4, &wardrobe };

	for (int kind = 0; kind < 6; kind++) {
		compartment_filled(&wardrobe, kind, 0);
		compartment_filled(&wardrobe, kind, 5);
		house_searched(&house, kind, 7);
		wardrobe_built(kind, 3);
	}
	for (int kind = 0; kind < 3; kind++) {
		coat_hung(&hall, kind, 0);
		coat_hung(&hall, kind, 16);
	}
	return 0;
}
