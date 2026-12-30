// Fixture of c2r's objects: a step back by the running program's number in front of a structure's last array, in a block of a size that the
// running program alone knows. gcc takes no part there: the rest of the block goes on in front of the array, type 1 as type 0. In front of
// an array in the middle there is nothing, nor in front of the last one of a named object. SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: run-open */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))
#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))

struct kite { int tails; short ribs[6]; char ribbon[]; };
struct sled { long load; int bells[4]; };
struct drum { int hits; union { long beats[3]; char skin[24]; } top; };

void *cut(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void measured(const char *what, long part, long all);
void greased(struct sled *s);

/* an array without a length */
void ribbon_wound(unsigned long bytes, int back)
{
	struct kite *k = cut(bytes);
	char *at = k->ribbon - back;

	measured("ribbon", PART(at), ALL(at));
}

/* one with a length, the last */
void bells_hung(unsigned long bytes, int first)
{
	struct sled *s = cut(bytes);
	int *bell = &s->bells[first];

	measured("bells", PART(bell), ALL(bell));
}

/* one in a union that is the last */
void skin_drawn(unsigned long bytes, long to)
{
	struct drum *d = cut(bytes);
	char *edge = d->top.skin + to;

	measured("skin", PART(edge), ALL(edge));
}

/* one in the middle */
void ribs_bent(unsigned long bytes, int from)
{
	struct kite *k = cut(bytes);
	short *rib = k->ribs + from;

	measured("ribs", PART(rib), ALL(rib));
}

/* the last one of a named object */
void bells_own(int first)
{
	struct sled s;
	int *bell = s.bells + first;

	greased(&s);
	measured("own bells", PART(bell), ALL(bell));
}
