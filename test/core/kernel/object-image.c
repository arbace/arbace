/* An address held as an integer in a part of a static object (doc/core/SPEC.md §15.80): a table's member that is a number to all who read it, `{ .extra = (word)&x }`.
   Rust's constants cast no pointer to an integer; the table is begun by a twin of its type and read by its own. Judged against gcc's object of this file, linked
   with object-image.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: struct c2r_ptrs_entry { */
/* c2r-text: static matches: c2r_rt::Image<[c2r_ptrs_entry; 6], [entry; 6]> */
/* c2r-text: pub static table: c2r_rt::Image< */
/* c2r-text: pub static mut slots: c2r_rt::Image<[*mut u8; 4], [u64; 4]> */
/* c2r-mutant: static-image */
/* c2r-mutant: image-zero */
/* c2r-mutant: word-still */
/* c2r-mutant: image-run */
typedef unsigned long word;
struct profile { int gears; long ratio[2]; };
struct entry { unsigned short maker, model; unsigned rev:4, rare:1; word extra; };
struct tray { char label; union { word raw; const struct profile *to; int small; } what; struct entry inner[2]; long last; };

static struct profile city = { 5, { 10, 20 } };
static const struct profile alpine = { 7, { 30, 40 } };
extern int outside(int);

/* rows with an address, one bytes on, a plain number, a function's, none */
static const struct entry matches[] = {
	{ 1, 2, 3, 1, (word)&city }, { 1, 3, 0, 0, (word)&alpine }, { 2, .extra = (word)&city.ratio[1] - 8 },
	{ 3, 9, 2, 0, 0xfee1dead0000UL }, { 4, .extra = (word)outside }, { 0 },
};
/* external, const and not; an array of numbers; the object's own address, a union's arm, a member two structures down */
const struct entry table[2] = { [1] = { .maker = 8, .extra = (word)&matches[2] } };
word slots[4] = { [1] = (word)&city, (word)&slots[3], 77 };
struct tray tray = { 'a', { (word)&alpine }, { [1].extra = 6 + (word)slots }, (long)&tray };
static struct tray quiet = { .label = 'q', .what.to = &alpine, .last = 12 };
/* mostly one row, itself with an address; and numbers mostly one address */
static const struct entry crowd[40] = { [0 ... 39] = { 6, 6, .extra = (word)&city }, [17] = { 5, .extra = 4 }, [30] = { 5, .extra = (word)&alpine } };
static word queue[24] = { [2 ... 20] = (word)&alpine, [5] = 1 };
static struct tray other = { .inner[0] = { 1, 1, 1, 1, (word)&quiet }, .last = 13 };

const struct entry *find(int maker, int model)
{
	const struct entry *m;
	for (m = matches; m->maker; m++)
		if (m->maker == maker && (!m->model || m->model == model)) return m;
	return 0;
}
long gear(int maker, int model) { const struct entry *m = find(maker, model); return m ? ((const struct profile *)m->extra)->ratio[0] : -1; }
word number(int i) { return matches[i].extra; }
long crowded(int i) { return crowd[i].maker * 100 + (crowd[i].extra == (word)&city) * 10 + (crowd[i].extra == (word)&alpine); }
long queued(void) { int i, n = 0; for (i = 0; i < 24; i++) n += queue[i] == (word)&alpine; queue[2] = 0; return n * 100 + (long)queue[5]; }
int bits(int i) { return matches[i].rev * 10 + matches[i].rare; }
int called(int v) { return ((int (*)(int))matches[4].extra)(v); }
int none(void) { return !matches[0].extra + 2 * !matches[5].extra + 4 * !slots[0]; }
/* written: a number again, whatever it was */
word swap(int i, word v) { word old = slots[i]; slots[i] = v; return old; }
long shift(void) { tray.inner[1].extra -= (word)slots; tray.what.raw = 9; return (long)tray.inner[1].extra + tray.what.small + (tray.last == (long)&tray); }
long still(void) { other.last++; quiet.last += 2; return other.last * 100 + quiet.last + ((struct tray *)other.inner[0].extra)->label; }
long sizes(void) { return sizeof matches / sizeof *matches * 100 + sizeof slots; }
void tune(long r) { ((struct profile *)matches[0].extra)->ratio[0] = r; }
