/* The address of a string literal, `&"tenor"`: a pointer to its array, the literal's own (doc/core/SPEC.md §15.80), in a function and in a static's table, where a member may hold it as an integer. A ring of
   church bells. Judged against gcc's object of this file, linked with object-literal-address.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: literal-address */
/* c2r-mutant: word-arm */
typedef unsigned long u64;
typedef unsigned short u16;
struct bell { u16 cwt; u64 name; const char (*note)[3]; };

static const struct bell ring[] = {
	{ 7, (u64)&"treble", &"f#" },
	{ 9, 0, 0 },
	{ 23, sizeof(u16) == 2 ? (u64)&"tenor" : 3, &"d " },
};

/* no other address in the table, or in the object, than an arm's of a constant condition */
static const struct { int day; u64 text; } peal[] = { { 1, 1 ? (u64)&"noon" : 8 }, { 6, sizeof(int) == 4 ? (u64)(ring + 1) : 0 }, { 7, 1 ? 5 : (u64)ring } };
u64 motto = 1 > 2 ? 9 : (u64)&"vivos voco";
const char *peal_text(void) { return (const char *)peal[0].text; }
u64 peal_ring(void) { return peal[1].text - (u64)ring + peal[2].text * 100 + (u64)peal[2].day * 1000; }

const char *bell_name(int i) { return (const char *)ring[i].name; }
int bell_note(int i, int k) { return ring[i].note ? (*ring[i].note)[k] : -1; }
int bell_cwt(int i) { return ring[i].cwt; }

/* a row of changes: the literal reached through its array's pointer */
int change(int row, int place)
{
	const char (*r)[7] = row & 1 ? &"214365" : &"123456";
	return (*r)[place] - '0' + (int)sizeof(*r);
}

/* a literal of another element's type, and one stepped over whole */
unsigned int clapper(int k) { return (*&u"\u2020x")[k]; }
u64 length(void) { const char (*p)[5] = &"rope"; return (u64)(p + 1) - (u64)p; }
