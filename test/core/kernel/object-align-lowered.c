/* A type may be given a smaller alignment by a typedef: `crate` wants 16 and `loose_crate`, the same type under another name, takes 8; `tin` wants 8 and `bent_tin` takes 4. Whoever has a pointer to the typedef may not believe more than the typedef says. The objects lie 8 past a multiple of 16 and 4 past a multiple of 8, and none of them is in this file: they are the harness's, and what comes here is a pointer. They are read, written and copied through such pointers, from a parameter and out of a structure that holds the pointers, and once a loose crate is handed on to a function that takes a plain `struct crate *`; the low bits of the address are asked: gcc gives 8 and 4, where a compiler that believes the type beneath gives 0. (gcc 15.2's own check, -fsanitize=alignment, finds misplaced accesses in the function with the plain pointer, tally, and nowhere else.) For contrast a crate and a tin of this file that lie as their own types ask: 0.
   A market hall: porters carry crates and tins, and set them down where there's room. Judged with object-align-lowered.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: (*(&raw mut (*t).dents as *mut c2r_rt::Unaligned<i16>)).0 = ( */
/* c2r-mutant: under-typedef */
struct crate { long weight; int apples; short price, bruised; long marks[2]; } __attribute__((__aligned__(16)));
typedef struct crate loose_crate __attribute__((__aligned__(8)));
struct tin { long grams; int price; short dents, label[3]; };
typedef struct tin bent_tin __attribute__((__aligned__(4)));
struct porter { int number; loose_crate *carries; bent_tin *pocket; struct porter *mate; };
_Static_assert(_Alignof(struct crate) == 16 && _Alignof(loose_crate) == 8 && _Alignof(struct tin) == 8 && _Alignof(bent_tin) == 4, "what each name asks for");
_Static_assert(sizeof(struct crate) == 32 && sizeof(struct tin) == 24, "and the room they take");

/* (no loose crate and no bent tin is an object of this file; these two lie as their types want it) */
static struct crate shop_window = { 30, 90, 9, 0, { 1, 1 } };
static struct tin tea = { 250, 12, 0, { 8, 8, 8 } };
/* the porters come empty-handed */
static struct porter young = { 2, 0, 0, 0 };
struct porter old = { 1, 0, 0, &young };
unsigned long past;

/* the crates, from a parameter */
long weigh(loose_crate *c) { past = (unsigned long)c & 15; return c->weight * 1000 + c->apples; }
void sell(loose_crate *c, int apples)
{
	c->apples -= apples;
	c->bruised = 0;
	past = (unsigned long)c & 15;
}
long chalk(loose_crate *c, int i, long mark)
{
	c->marks[i] += mark;
	past = (unsigned long)c & 15;
	return c->marks[0] - c->marks[1];
}
/* a whole one: from loose to loose, and into the window */
void repack(loose_crate *to, loose_crate *from)
{
	*to = *from;
	to->price++;
	past = (unsigned long)to & 15;
}
int show_off(struct crate *window, loose_crate *from)
{
	*window = *from;
	window->bruised = -1;
	past = (unsigned long)from & 15;
	return (unsigned long)window & 15;
}
static struct crate as_it_stands(loose_crate *c) { return *c; }
long guess(loose_crate *c, int more)
{
	struct crate seen = as_it_stands(c);
	seen.apples += more;
	past = (unsigned long)c & 15;
	return seen.weight * seen.apples + seen.marks[1];
}
/* the tins */
long shake(bent_tin *t, int i)
{
	t->grams -= 5;
	t->dents++;
	past = (unsigned long)t & 7;
	return t->grams + t->label[i];
}
void swap_tins(bent_tin *a, bent_tin *b)
{
	struct tin t = *a;
	*a = *b;
	*b = t;
	past = (unsigned long)b & 7;
}
/* a crate by its plain name, from which a compiler may think that it lies at a multiple of 16; but the one who hands it over has a loose one */
static long tally(struct crate *c, int eaten)
{
	struct crate before = *c;
	c->apples -= eaten;
	c->marks[1] += before.marks[0];
	past = (unsigned long)c & 15;
	return before.weight * c->apples + before.marks[1];
}
long hand_over(loose_crate *c, int eaten) { return tally(c, eaten) + c->price; }
/* into the structure that holds the pointers, and out of it */
void load(struct porter *p, loose_crate *c, bent_tin *t)
{
	p->carries = c;
	p->pocket = t;
	past = (unsigned long)p->carries & 15;
}
struct porter *mate_of(struct porter *p) { return p->mate; }
long ask_the_porter(struct porter *p, int apples)
{
	p->carries->apples += apples;
	p->mate->carries->weight += apples / 10;
	past = (unsigned long)p->mate->carries & 15;
	return p->mate->carries->weight * 100 + p->carries->price;
}
long empty_the_pocket(struct porter *p)
{
	long grams = p->pocket->grams;
	p->pocket->grams = 0;
	*p->mate->pocket = *p->pocket;
	past = (unsigned long)p->mate->pocket & 7;
	return grams + p->mate->pocket->price;
}
/* for contrast, by the types themselves */
long weigh_the_window(struct crate *c, struct tin *t)
{
	c->weight += t->grams;
	t->price++;
	past = ((unsigned long)c & 15) + ((unsigned long)t & 7);
	return c->weight;
}

/* what lies where, for the harness */
struct crate *the_window(void) { return &shop_window; }
struct tin *the_tea(void) { return &tea; }
