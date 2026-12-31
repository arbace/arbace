/* Objects of a type that wants an alignment of 64 are declared with 8 inside a block: a static with an initializer and one without, two statics of one name in two functions, one that another file defines and the block only declares, and one of the function's own frame. The statics lie 48 past a multiple of 64. The address of each is handed to a helper that isn't taken into its caller; the helper reads and writes there, at the guest too, and gives the address's low bits: gcc gives them as they are, where a compiler that believes the type gives 0. The stage, of another type, lies as its type asks: 0.
   A puppet theatre: whoever plays brings the puppet along and hands it to a helper. Judged with object-align-inside.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: play_the_prince: static: the static prince, aligned to 8, less than its type's 64 */
/* c2r-refused: play_the_ghost: static: the static ghost, aligned to 8, less than its type's 64 */
/* c2r-refused: play_the_old_king: static: the static king, aligned to 8, less than its type's 64 */
/* c2r-refused: play_the_young_king: static: the static king, aligned to 8, less than its type's 64 */
/* c2r-printed: dress repair lend sweep play_the_guest play_with_a_sock clean_the_stage */
/* c2r-text: (*(&raw mut (*p).hats as *mut c2r_rt::Unaligned<i16>)).0 = ( */
/* c2r-mutant: under-type */
/* c2r-mutant: under-block */
struct puppet { long strings; int paint; short nose, hats; unsigned char voice[8]; } __attribute__((__aligned__(64)));
struct stage { int boards; short curtains, candles; long takings; } __attribute__((__aligned__(64)));
/* what a play leaves for the harness: where the puppet lies, by its name; the low bits, as the helper said; and what the helper gave */
struct bill { unsigned long at, past; long gave; };
#define IN_THE_BOX __attribute__((__aligned__(8), __section__(".puppet_box")))
#define BY_ITSELF __attribute__((__noinline__))
_Static_assert(sizeof(struct puppet) == 64 && sizeof(struct stage) == 64, "each fills its place");

/* the helpers */
static BY_ITSELF long dress(struct puppet *p, int hats, unsigned long *past)
{
	p->hats += hats;
	p->paint = p->paint * 2 + 1;
	*past = (unsigned long)p & 63;
	return p->strings + p->hats;
}
static BY_ITSELF long repair(struct puppet *p, int strings, unsigned long *past)
{
	p->strings += strings;
	p->nose--;
	p->voice[0]++;
	*past = (unsigned long)p & 63;
	return p->strings * 10 + p->voice[0];
}
static BY_ITSELF long lend(struct puppet *p, struct puppet *twin, unsigned long *past)
{
	p->hats--;
	*twin = *p;
	*past = (unsigned long)p & 63;
	return twin->strings + twin->paint + twin->nose + twin->hats;
}
static BY_ITSELF long sweep(struct stage *s, int guests, unsigned long *past)
{
	s->takings += guests * 3;
	s->candles--;
	*past = (unsigned long)s & 63;
	return s->takings + s->boards;
}

/* a static with an initializer */
void play_the_prince(int hats, struct bill *b)
{
	if (hats > 0) {
		static struct puppet prince IN_THE_BOX = { 9, 100, 2, 1, "clear" };
		b->gave = dress(&prince, hats, &b->past);
		b->at = (unsigned long)&prince;
	}
}
/* and one without */
void play_the_ghost(int strings, struct bill *b)
{
	static struct puppet ghost IN_THE_BOX;
	b->gave = repair(&ghost, strings, &b->past);
	b->at = (unsigned long)&ghost;
}
/* two kings, who have never met */
void play_the_old_king(int hats, struct bill *b)
{
	static struct puppet king IN_THE_BOX = { 12, 50, 7, 0, "hoarse" };
	b->gave = dress(&king, hats, &b->past);
	b->at = (unsigned long)&king;
}
void play_the_young_king(int strings, struct bill *b)
{
	static struct puppet king IN_THE_BOX = { 5, 60, 3, 0, "loud" };
	b->gave = repair(&king, strings, &b->past);
	b->at = (unsigned long)&king;
}
/* a guest from another theatre, who pays with a hat, and the copy that's made of him */
void play_the_guest(int nose, struct bill *b)
{
	static struct puppet twin;
	{
		extern struct puppet guest __attribute__((__aligned__(8)));
		guest.nose = nose;
		b->gave = lend(&guest, &twin, &b->past);
		b->at = (unsigned long)&guest;
	}
	b->gave = b->gave * 100 + twin.voice[1];
}
/* a sock, for this evening only */
void play_with_a_sock(int strings, struct bill *b)
{
	struct puppet sock __attribute__((__aligned__(8))) = { 1, 3, 1, 0, "muffled" };
	b->gave = repair(&sock, strings, &b->past);
	b->gave += dress(&sock, 2, &b->past);
	b->at = (unsigned long)&sock;
	b->gave = b->gave * 1000 + sock.paint * 10 + sock.hats;
}
/* and the boards they stand on */
void clean_the_stage(int guests, struct bill *b)
{
	static struct stage small = { 40, 2, 12, 500 };
	b->gave = sweep(&small, guests, &b->past);
	b->at = (unsigned long)&small;
}
