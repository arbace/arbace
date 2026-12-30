/* An object whose own `aligned` is smaller than its type's: C lets it lie at any multiple of 32, though the type asks for 512, and a compiler that writes or reads it as a value of the type may take its address for a multiple of 512 and answer a question about the address's low bits wrongly.
   Barges along a quay, whose berths begin every 512 metres while a barge may be made fast at any bollard, one every 32; an address is a metre of the quay. Seven barges are this file's, each with functions of its own; the eighth, `hemp`, is defined in another file and only declared here, with the smaller `aligned` too. The section and the harness's own object, which stands in it first, see to it that no barge lies at the head of a berth.
   Judged with object-under-aligned.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: less than its type, given to another as a pointer to the type */
/* c2r-statics: coal flax malt rye */
/* c2r-left: load_salt send_oats send_wine */
/* c2r-text: ).0.wrapping_add(tons as i64) */
/* c2r-text: *(&raw const hemp.crew as *const c2r_rt::Unaligned<i16>) */
/* c2r-text:     } as *mut u8 as *mut i64; */
/* c2r-text: _flax.tons as *mut u8 as *mut i64, tons) */
/* c2r-mutant: under-plain */
/* c2r-mutant: under-handed */
/* c2r-mutant: under-member */
struct barge { long tons; short crew; unsigned char hatches[6]; } __attribute__((__aligned__(512)));
#define MOORED __attribute__((__aligned__(32), __section__(".quay")))
#define BERTH_OF(b) ((unsigned long)&(b) & ~511UL)
static struct barge rye MOORED = { 40, 3, { 1, 1 } };
static struct barge salt MOORED = { 25, 2, { 1 } };
static struct barge coal MOORED = { 90, 5, { 1, 2, 3, 4 } };
static struct barge wine MOORED = { 12, 4, { 7 } };
static struct barge oats MOORED = { 33, 2, { 1, 0, 1 } };
static struct barge malt MOORED = { 58, 3, { 1, 1, 1 } };
static struct barge flax MOORED = { 17, 2, { 5 } };
extern struct barge hemp MOORED;
extern struct barge *at_the_lock;
int weigh(const struct barge *);

/* written through its address, then: the head of the berth it lies in */
unsigned long load_rye(int tons) { (&rye)->tons += tons; return BERTH_OF(rye); }

/* the same, written by a function that is handed a pointer to the type */
static inline void stow(struct barge *b, int tons, int hands) { b->tons = tons; b->crew = hands; }
unsigned long load_salt(int tons) { stow(&salt, tons, tons / 10); return BERTH_OF(salt); }

/* the address as a number and as one of bytes, nothing read or written as the type */
unsigned long berth_of_coal(void) { return BERTH_OF(coal); }
int soot_on_coal(int salt_water)
{
	const unsigned char *plank = (const unsigned char *)&coal;
	int soot = salt_water;
	for (unsigned i = 0; i < sizeof coal; i++) soot = soot * 3 % 1009 + plank[i];
	return soot;
}

/* the address in a pointer of the type, which others read */
void send_wine(void) { at_the_lock = &wine; }
/* and handed to a function outside */
int send_oats(int toll) { return weigh(&oats) * toll; }

/* written through the address of its first member, which is the barge's own: kept in a local pointer */
unsigned long unload_malt(int tons)
{
	long *hold = &malt.tons;
	*hold -= tons;
	return BERTH_OF(malt);
}
/* and handed to a function that knows a load and no barge */
static inline void double_up(long *load, int more) { *load = *load * 2 + more; }
unsigned long load_flax(int tons) { double_up(&flax.tons, tons); return BERTH_OF(flax); }

/* another file's barge: written by its name, then the head of its berth */
unsigned long load_hemp(int tons) { hemp.tons += tons; return BERTH_OF(hemp); }
/* and only read, then how far past that head it lies: the address's low bits */
unsigned long past_hemp(int *hands) { *hands = hemp.crew; return (unsigned long)&hemp & 511; }

/* the metre at which each lies, for the harness: a number only */
unsigned long bow(int barge)
{
	switch (barge) {
	case 0: return (unsigned long)&rye;
	case 1: return (unsigned long)&salt;
	case 2: return (unsigned long)&coal;
	case 3: return (unsigned long)&wine;
	case 4: return (unsigned long)&oats;
	case 5: return (unsigned long)&hemp;
	case 6: return (unsigned long)&malt;
	default: return (unsigned long)&flax;
	}
}
