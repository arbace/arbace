// Fixture of c2r's objects: a block that ends inside an array in the middle of its structure. Where the running program alone knows the size, the
// array has the block's rest, and a step back finds so much more, the array's own bytes at most; a block of a constant size counts whole.
// SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: run-room */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct scroll { long year; char verse[40]; int seal; };

void *torn(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void read_out(const char *what, long bytes);

/* the array's start, then some way back or on */
void verse_read(unsigned long bytes, int step)
{
	struct scroll *s = torn(bytes);
	char *word = s->verse + step;

	read_out("verse", PART(word));
}

/* a pointer kept, then moved back */
void verse_again(unsigned long bytes, int back)
{
	struct scroll *s = torn(bytes);
	char *word = s->verse;

	word -= back;
	read_out("again", PART(word));
}

/* always twenty bytes: twelve of the verse */
void scrap_read(int step)
{
	struct scroll *s = torn(20);
	char *word = s->verse + step;

	read_out("scrap", PART(word));
}
