/* The low bits of an address, asked for after the address has been used. C says that an access through a `long *` needs an address that is a multiple of eight, so a compiler may take the access for a proof that the low bits are nought and drop every question that comes after it; gcc keeps the question. This program hands its functions crooked addresses, and the machine does the access all the same, so each of them must find that out: from an integer made of the address before the access, past a condition and what is done in it, after an access through a volatile pointer, in an inline function of its own, and for a structure with a larger alignment than its members need. In sweep_a_corner the question comes before the access, and nobody may drop it.
   A mosaic is laid: every stone has its place on the chalk lines, eight steps apart, and the foreman wants to know which ones lie beside them. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-aliasing -fno-pie */
/* c2r-opt: 2 */
/* c2r-under: mask-proved */
/* c2r-without: infer-alignment lift_a_stone name_the_colour paint_a_stone press_a_stone weigh_a_slab */
struct tile { int size, age; long colour; };
struct slab { long weight; short corners[4]; } __attribute__((__aligned__(32)));

void call_the_foreman(const char *who, unsigned long beside);
void cover_the_floor(int buckets);

int puddles;

/* the address goes into an integer first, then the stone goes into its place, then the integer is looked at */
void press_a_stone(long *place, long stone)
{
	unsigned long where = (unsigned long)place;
	*place = stone;
	if (where & 7)
		call_the_foreman("press_a_stone", where & 7);
}

/* the stone is read; if it rains there's something else to do; and only then the question */
long lift_a_stone(const long *place, int rain)
{
	long stone = *place;
	if (rain > 2) {
		puddles += rain;
		cover_the_floor(rain / 2);
		stone -= 100;
	}
	if (stone < 0)
		stone = 0;
	if (((unsigned long)place & (sizeof(long) - 1)) != 0) {
		puddles++;
		call_the_foreman("lift_a_stone", (unsigned long)place & (sizeof(long) - 1));
	}
	return stone;
}

/* the same with an access that must be done as it's written */
void paint_a_stone(long *place, long colour)
{
	volatile long *wet = place;
	*wet = colour;
	if ((unsigned long)place % 8)
		call_the_foreman("paint_a_stone", (unsigned long)place % 8);
}

static inline int lies_beside(const void *thing)
{
	return ((unsigned long)thing & 7) != 0;
}

/* a member is read, and somebody else asks */
long name_the_colour(const struct tile *t)
{
	long colour = t->colour * 10 + 1;
	if (lies_beside(t))
		call_the_foreman("name_the_colour", (unsigned long)t & 7);
	return colour;
}

/* a slab lies on every fourth line only: five low bits, and its first member is what's written */
void weigh_a_slab(struct slab *s, long weight)
{
	s->weight = weight;
	if ((unsigned long)s & 31)
		call_the_foreman("weigh_a_slab", (unsigned long)s & 31);
}

/* the other way round: first the question, then the access */
long sweep_a_corner(long *place)
{
	if ((unsigned long)place & 7)
		call_the_foreman("sweep_a_corner", (unsigned long)place & 7);
	return *place + 3;
}
