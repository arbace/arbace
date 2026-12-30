/* The bytes behind a pointer, __builtin_object_size's and the dynamic one's answer (doc/core/SPEC.md §15.56): of an object the operand
   names, and in an always_inline function those of the pointer its call gives it, handed on by one parameter more. Each check beside
   an access that runs past the object's end stops the program, as gcc's object does; a pointer nobody knows stops nothing.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-bytes.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: os-unknown */
/* c2r-mutant: os-params */
/* c2r-mutant: os-closest */
#define ALWAYS inline __attribute__((__always_inline__))
#define WHOLE(p) __builtin_dynamic_object_size(p, 0)
#define PART(p) __builtin_dynamic_object_size(p, 1)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__, __cold__));

struct packet { int kind; char name[8]; struct { short a; char tag[4]; } in; long end; };
struct packet shared;
char line[16];

/* the answers themselves, each of a place the operand names */
void answers(size *a)
{
	struct packet p = { 1 };
	char grid[3][5];
	grid[0][0] = 0;
	a[0] = WHOLE(&p); a[1] = PART(p.name); a[2] = WHOLE(p.name); a[3] = PART(p.in.tag);
	a[4] = PART(&p.name[3]); a[5] = WHOLE(line + 4); a[6] = PART(grid[1]); a[7] = WHOLE((void *)&shared.end);
	a[8] = __builtin_object_size("four", 0); a[9] = PART(&p.kind); a[10] = __builtin_object_size(&line[20], 0);
	a[11] = (size)p.kind + grid[0][0];
}
/* the same of types a typedef names */
typedef char text[16];
typedef struct { short head; text body; text *next; } page;
void typed(size *a, page *q)
{
	page p = { 1 };
	text t[2];
	t[0][0] = 0;
	a[0] = WHOLE(&p); a[1] = PART(p.body); a[2] = PART(q->body); a[3] = WHOLE(t[1]); a[4] = PART(&p.body[5]); a[5] = (size)p.head + t[0][0];
}
/* none: a pointer from elsewhere, an element at a number that varies; the least of none is 0 */
void nobody(size *a, char *p, int i)
{
	a[0] = WHOLE(p); a[1] = PART(p + 1); a[2] = __builtin_object_size(p, 2); a[3] = __builtin_object_size(p, 3);
	a[4] = WHOLE((i++, line)); a[5] = i;
}

#define UNKNOWN ((size)-1)
/* asked where the call stands and handed over as a number: how many slots of a ring's end may be filled */
struct ring { unsigned at; short slot[6]; short after; };
static struct ring loop;
static ALWAYS unsigned slots(size bytes, unsigned upto)
{
	if (bytes == UNKNOWN) return upto;
	unsigned most = bytes / sizeof(short);
	if (upto > most) stop(most, upto);
	return upto;
}
#define SLOTS(place, upto) slots(PART(place), upto)
int fill(unsigned n, short v) { unsigned end = SLOTS(loop.slot, loop.at + n); while (loop.at < end) loop.slot[loop.at++] = v; return loop.slot[0] * 10 + loop.at + loop.after; }
int fill_own(unsigned n) { short own[4] = { 1, 2, 3, 4 }; for (unsigned i = SLOTS(&own[1], n); i-- > 0;) own[i + 1] = 9; return own[0] * 100 + own[1] * 10 + own[3]; }
void fill_any(short *to, unsigned n) { for (unsigned i = SLOTS(to, n); i-- > 0;) to[i] = i; }

/* asked inside, of the parameter: a record's fields laid byte by byte, each into what is left of the box from its place on */
struct parcel { char mark; int weight; long code; };
static ALWAYS void lay(unsigned char *const at, unsigned long value, int bytes)
{
	const size left = WHOLE(at);
	for (int i = 0; i < bytes; i++, value >>= 8) {
		if (left != UNKNOWN && left == (size)i) stop(left, bytes);
		at[i] = value;
	}
}
long pack(const struct parcel *in, int digits)
{
	unsigned char box[9] = { 0 };
	long all = 0;
	lay(box, in->mark, 1); lay(box + 1, in->weight, 4); lay(&box[5], in->code, digits);
	for (int i = 0; i < 9; i++) all = all * 3 + box[i];
	return all;
}
void pack_any(unsigned char *out, const struct parcel *in, int digits) { lay(out, in->code, digits); lay(out + digits, in->mark, 1); }

/* through a second one: names in a table, one too long for its row cut or refused, dots behind a short one to the row's end */
struct names { struct { char text[6]; } row[2]; char last[4]; int cut; };
static ALWAYS int fits(const char *const row, size letters) { return PART(row) > letters; }
static ALWAYS void behind(char *const row, size used) { size all = PART(row); if (all != UNKNOWN) __builtin_memset(row + used, '.', all - used); }
static ALWAYS int enter(char *const row, const char *name, int whole)
{
	size n = 0;
	while (name[n] && fits(row, n + 1)) { row[n] = name[n]; n++; }
	if (name[n] && whole) stop(n, n + 1);
	row[n] = 0;
	behind(row, n + 1);
	return name[n] != 0;
}
void list(struct names *out, const char *a, const char *b, const char *c, int whole)
{
	struct names t = { .cut = 0 };
	t.cut += enter(t.row[0].text, a, whole); t.cut += enter(t.row[1].text, b, whole); t.cut += enter(t.last, c, whole);
	*out = t;
}
int list_line(const char *name) { return enter(line, name, 1); }
int list_any(char *row, const char *name) { return enter(row, name, 1); }
/* a part ends no further than the object the pointer names, whatever type it is read with; a part outside it has none */
struct wide { char left[16], right[16]; };
void narrow(size *a)
{
	char b[4] = "123";
	struct wide *w = (struct wide *)b;
	a[0] = PART(w->left); a[1] = PART(&w->left[1]); a[2] = WHOLE(w->left); a[3] = PART(w->right); a[4] = PART((*(struct wide *)b).left);
	a[5] = __builtin_object_size(w->left, 3); a[6] = b[0];
}
/* a pointer made of itself: read once, and unknown (never run) */
size itself(void) { const char *p = p + 1; return WHOLE(p); }
