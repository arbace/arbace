// The harness of object-late-part.c.
#include <stdio.h>
#include <string.h>
struct desk { char lid[6]; char drawer[14]; int legs; char shelf[8]; };
void desk_own(void);
void desk_built(unsigned long bytes);
void desk_plain(unsigned long bytes);

static _Alignas(16) char wood[96];
void *built(unsigned long bytes) { return bytes <= sizeof(wood) ? wood : 0; }
void dusted(void *what) { memset(what, 'd', sizeof(struct desk)); }
void spilled(const char *what, int things) { printf("%s: %d spilled\n", what, things); }
void opened(const char *what, const char *from, long part, long all)
{
	printf("%s: %c, part %ld, all %ld\n", what, *from, part, all);
}

int main(void)
{
	desk_own();
	desk_built(sizeof(struct desk));
	desk_built(50);
	desk_plain(sizeof(struct desk));
	desk_plain(50);
	return 0;
}
