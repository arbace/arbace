/* Members of packed structures that lie at odd addresses are reached in one expression each by way of their own address or of an array's name: `*m->winds`, `*(m->winds + 2)`, `*&m->winds[1]`, `*&m->number`, the elements of a flexible array at the end and a member of such an element, and an address handed to __builtin_add_overflow. Read, written and added to; after each as many low bits of the member's address are asked as its type wants to be 0: gcc gives them as they are, 1 or 3 or 7, where a compiler that believes the type gives 0. gcc 15.2's own check (-fsanitize=alignment) finds a misplaced access in one of the forms only, the array's name with a running index, `*(m->winds + i)`; and where it has to mind (-mstrict-align, at -O1) it goes byte by byte in all of them but the running index, for the builtin too. Two reads are volatile, and theirs are the only members reached that lie where their type asks, in a message and a burst of their own, packed like the others: 0. For a volatile access stays one load in the Rust, as gcc makes one of it without that option, and others may write there meanwhile; so its place has to be right. For contrast the same members by a copy of their bytes, and by a structure that isn't packed.
   A weather balloon sends messages down, with no byte to spare, and the ground station corrects them where they lie; what it keeps for itself has room enough. Judged with object-align-packed-way.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: (*(&raw mut (*m).number as *mut c2r_rt::Unaligned<i32>)).0 = ( */
/* c2r-text: &raw mut (*(&raw mut (*m).list as *mut reading).wrapping_add(i as usize)).heat */
/* c2r-mutant: lent-plain */
/* c2r-mutant: lent-volatile */
#define SQUEEZED __attribute__((__packed__))
#define IN_THE_TAPE __attribute__((__aligned__(1), __section__(".tape")))
#define ON_THE_LEVEL __attribute__((__aligned__(1), __section__(".level_tape")))
struct reading { short hour, cloud; int heat; };
struct SQUEEZED message { unsigned char kind, sender; short winds[4]; int number; long height; unsigned char count, sum; struct reading list[]; };
struct SQUEEZED burst { unsigned char kind, sum; int number; short gusts; int list[]; };
/* the station's own, with room */
struct sheet { int number; short winds[4]; long height; struct reading list[3]; };
_Static_assert(sizeof(struct message) == 24 && sizeof(struct burst) == 8 && sizeof(struct reading) == 8, "not a byte to spare");

/* 48, 40 and 32 bytes, each a multiple of 8: behind something odd they all lie at odd places, and at the same ones whichever comes first; and each member that is wider than a byte is an even number of bytes into its message, so it lies at an odd place too */
static struct message morning IN_THE_TAPE = { 'm', 7, { 11, -12, 13, 14 }, 1001, 20000, 3, 0, { { 6, 1, -40 }, { 7, 2, -35 }, { 8, 3, -30 } } };
static struct message evening IN_THE_TAPE = { 'e', 9, { 21, 22, -23, 24 }, 2147483000, 31000, 2, 0, { { 18, 4, -50 }, { 19, 5, -55 } } };
static struct burst storm IN_THE_TAPE = { 's', 0, 77, 6, { 100, 200, 300, 400, 500, 600 } };
/* and these two for the volatile reads: 40 and 24 bytes, each a multiple of 4, and so are the places of the readings' heat and of the strokes in them; behind something that ends at a multiple of 4, those lie as an int asks, in either order */
static struct message noon ON_THE_LEVEL = { 'n', 8, { 31, 32, 33, -34 }, 1200, 25000, 2, 0, { { 12, 6, -45 }, { 13, 7, -48 } } };
static struct burst squall ON_THE_LEVEL = { 'q', 0, 88, 4, { 15, 25, 35, 45 } };
static struct sheet kept = { 5, { 1, 2, 3, 4 }, 100, { { 1, 0, 10 }, { 2, 0, 20 }, { 3, 0, 30 } } };
unsigned long past;

/* *m->winds */
int first_wind(struct message *m) { past = (unsigned long)m->winds & 1; return *m->winds; }
void set_first_wind(struct message *m, int wind) { *m->winds = wind; past = (unsigned long)m->winds & 1; }
/* *(m->winds + 2) */
int third_wind(struct message *m) { past = (unsigned long)(m->winds + 2) & 1; return *(m->winds + 2); }
void add_third_wind(struct message *m, int wind) { *(m->winds + 2) += wind; past = (unsigned long)(m->winds + 2) & 1; }
/* (with a running index gcc itself takes the place for as well aligned as a short asks: the array's name has become a pointer to short; the Rust doesn't) */
void add_a_wind(struct message *m, int i, int wind) { *(m->winds + i) += wind; past = (unsigned long)(m->winds + i) & 1; }
/* *&m->winds[1] */
int second_wind(struct message *m) { past = (unsigned long)&m->winds[1] & 1; return *&m->winds[1]; }
void turn_second_wind(struct message *m) { *&m->winds[1] = -*&m->winds[1]; past = (unsigned long)&m->winds[1] & 1; }
/* *&m->number, *&m->height */
int number_of(struct message *m) { past = (unsigned long)&m->number & 3; return *&m->number; }
void renumber(struct message *m, int by) { *&m->number += by; past = (unsigned long)&m->number & 3; }
void lift(struct message *m, long by) { *&m->height += by; past = (unsigned long)&m->height & 7; }

/* the flexible array: a whole element, */
int copy_reading(struct message *m, int from, int to)
{
	struct reading r = m->list[from];
	r.cloud++;
	m->list[to] = r;
	past = (unsigned long)&m->list[to] & 3;
	return r.hour * 100 + r.heat;
}
/* a member of one, */
int heat_at(struct message *m, int i) { past = (unsigned long)&m->list[i].heat & 3; return m->list[i].heat; }
void warm_up(struct message *m, int i, int by) { m->list[i].heat += by; m->list[i].hour = i; past = (unsigned long)&m->list[i].heat & 3; }
/* the same read as volatile: one load, for others may write there meanwhile, so it needs the right place, and gets it in `noon`, */
int heat_once(struct message *m, int i) { past = (unsigned long)&m->list[i].heat & 3; return *(volatile int *)&m->list[i].heat; }
/* and one of plain numbers */
int strokes(struct burst *b, int i) { past = (unsigned long)&b->list[i] & 3; return b->list[i]; }
void more_strokes(struct burst *b, int i, int by) { b->list[i] += by; b->list[i + 1] = by; past = (unsigned long)&b->list[i] & 3; }
/* (as volatile again, in `squall`) */
int strokes_once(struct burst *b, int i) { past = (unsigned long)&b->list[i] & 3; return *(volatile int *)&b->list[i]; }

/* the address to a builtin that writes there */
int count_on(struct message *m, int by) { int over = __builtin_add_overflow(*&m->number, by, &m->number); past = (unsigned long)&m->number & 3; return over; }
int count_strokes_on(struct burst *b, int i, int by) { int over = __builtin_add_overflow(b->list[i], by, &b->list[i]); past = (unsigned long)&b->list[i] & 3; return over; }

/* for contrast: the bytes copied out and in, */
int by_copy(struct message *m, int i, int by)
{
	short winds[4];
	int heat;
	__builtin_memcpy(winds, m->winds, sizeof winds);
	__builtin_memcpy(&heat, (const char *)m + sizeof *m + i * sizeof(struct reading) + __builtin_offsetof(struct reading, heat), sizeof heat);
	*(winds + 2) += by;
	*&winds[1] -= by;
	heat += by;
	__builtin_memcpy(m->winds, winds, sizeof winds);
	__builtin_memcpy((char *)m + sizeof *m + i * sizeof(struct reading) + __builtin_offsetof(struct reading, heat), &heat, sizeof heat);
	past = (unsigned long)m & 7;
	return *winds + heat;
}
/* and a sheet with room */
int by_sheet(struct sheet *s, int i, int by)
{
	*s->winds += by;
	*(s->winds + 2) = by;
	*&s->winds[1] -= *&s->number;
	s->list[i].heat += by;
	past = (unsigned long)&s->list[i].heat & 3;
	return *(volatile int *)&s->list[i].heat + __builtin_add_overflow(*&s->number, by, &s->number);
}

/* where they lie, for the harness */
unsigned char *tape(int which)
{
	switch (which) {
	case 0: return (unsigned char *)&morning;
	case 1: return (unsigned char *)&evening;
	case 2: return (unsigned char *)&storm;
	case 3: return (unsigned char *)&noon;
	case 4: return (unsigned char *)&squall;
	default: return (unsigned char *)&kept;
	}
}
