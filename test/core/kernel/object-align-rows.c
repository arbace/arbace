/* Rows of a type that wants an alignment of 64, declared with 8 and lying 48 past a multiple of 64, are reached through pointers to arrays: to a row of four, to two ranks of three, to a row whose length is a parameter, through a pointer to a pointer, and by the odd form with the index before the bracket. Each time an element is read and written, and the low bits of its address are asked: gcc gives 48, where a compiler that believes the type gives 0. The bells, of another type, lie as theirs asks: 0.
   An organ: flutes in one row, reeds in two ranks, a chime of bells. Judged with object-align-rows.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: flutes humming reeds */
/* c2r-text: (*(&raw mut (*row)[i as usize].pitch as *mut c2r_rt::Unaligned<i16>)).0 = ( */
/* c2r-mutant: under-type */
/* c2r-mutant: under-array */
/* c2r-mutant: under-through */
struct pipe { long length; int air; short pitch, dents; unsigned char stop[12]; } __attribute__((__aligned__(64)));
struct bell { int weight, strokes; short crack; } __attribute__((__aligned__(64)));
#define CROWDED __attribute__((__aligned__(8), __section__(".organ_loft")))
_Static_assert(sizeof(struct pipe) == 64 && sizeof(struct bell) == 64, "each fills its place");

static struct pipe flutes[4] CROWDED = { { 800, 1, 60, 0, "flute c" }, { 700, 2, 62, 1, "flute d" }, { 600, 3, 64, 0, "flute e" }, { 550, 4, 65, 2, "flute f" } };
static struct pipe reeds[2][3] CROWDED = {
	{ { 400, 5, 48, 0, "reed c" }, { 380, 6, 50, 3, "reed d" }, { 360, 7, 52, 0, "reed e" } },
	{ { 200, 8, 72, 1, "small c" }, { 190, 9, 74, 0, "small d" }, { 180, 10, 76, 4, "small e" } },
};
static struct pipe humming CROWDED = { 1600, 20, 36, 0, "bourdon" };
static struct bell chime[3] = { { 90, 0, 0 }, { 70, 0, 1 }, { 50, 0, 0 } };
struct pipe *drone = &humming;
unsigned long past;

/* (*p)[4] */
static long file_down(struct pipe (*row)[4], int i, int by)
{
	(*row)[i].length -= by;
	(*row)[i].pitch++;
	past = (unsigned long)&(*row)[i] & 63;
	return (*row)[i].length;
}
long file_the_flutes(int i, int by) { return file_down(&flutes, i, by); }
/* a whole one within the row */
static int copy_within(struct pipe (*row)[4], int from, int to)
{
	(*row)[to] = (*row)[from];
	(*row)[to].stop[0] = 'F';
	past = (unsigned long)&(*row)[to] & 63;
	return (*row)[to].air;
}
int spare_flute(int from, int to) { return copy_within(&flutes, from, to); }
/* (*p)[2][3] */
static int blow(struct pipe (*ranks)[2][3], int rank, int key)
{
	(*ranks)[rank][key].air += 100;
	(*ranks)[rank][key].dents = 0;
	past = (unsigned long)&(*ranks)[rank][key] & 63;
	return (*ranks)[1 - rank][key].air + (*ranks)[rank][key].air;
}
int blow_the_reeds(int rank, int key) { return blow(&reeds, rank, key); }
/* (*p)[n], and the row behind it */
static long measure(int n, struct pipe (*row)[n], int rank)
{
	long length = 0;
	for (int i = 0; i < n; i++) {
		length += (*row)[i].length + row[rank][i].length * 1000;
		row[rank][i].pitch -= 12;
	}
	past = (unsigned long)&row[rank][n - 1] & 63;
	return length + (long)(sizeof *row / sizeof **row);
}
long measure_reeds(int n) { return measure(n, reeds, 1); }
long measure_flutes(int n) { return measure(n, &flutes, 0); }
/* a pointer to the pointer */
static int pull_stop(struct pipe **which, int air)
{
	(*which)->air -= air;
	(**which).dents += 2;
	past = (unsigned long)*which & 63;
	return (*which)->air * 100 + (**which).pitch;
}
int pull_the_drone(int air) { return pull_stop(&drone, air); }
int pull_a_reed(int key, int air)
{
	struct pipe *reed = &reeds[0][key];
	return pull_stop(&reed, air);
}
/* the index first */
static long tap(struct pipe *p, int i)
{
	i[p].length += i;
	i[p].stop[1] = 'L';
	past = (unsigned long)&i[p] & 63;
	return i[p].length + 0[p].pitch;
}
long tap_a_flute(int i) { return tap(flutes, i); }
/* and the bells */
static int ring(struct bell (*row)[3], int i, int times)
{
	(*row)[i].strokes += times;
	i[*row].weight--;
	past = (unsigned long)&(*row)[i] & 63;
	return (*row)[i].weight * times;
}
int ring_the_chime(int i, int times) { return ring(&chime, i, times); }

/* where they stand, for the harness: numbers only; 0 to 3 the flutes, 4 to 9 the reeds, 10 the drone, 11 to 13 the bells */
unsigned long place(int which)
{
	if (which < 4) return (unsigned long)&flutes[which];
	if (which < 10) return (unsigned long)&reeds[(which - 4) / 3][(which - 4) % 3];
	if (which < 11) return (unsigned long)&humming;
	return (unsigned long)&chime[which - 11];
}
