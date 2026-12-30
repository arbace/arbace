/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: data-skew
   nobj-mutant-i386: byte:head:5
   nobj-mutant-i386: long-eight
   Data alone for i386 (k16-1227): pointers and longs of 4 bytes, long longs at a multiple of 4, addresses with offsets, bit-fields, strings,
   a const table, zeroed objects. Own code. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
struct head { u8 kind; long count; u64 whole; const char *name; u16 last; };
extern struct head other;
struct head head = { 7, -2, 0x1122334455667788ULL, "a name" + 2, 0xbeef };
const char banner[] = "a sentence of ours that is long enough to be past thirty-one bytes";
static long cells[4] = { 1, 2, 3, 4 };
long *const ends[3] = { cells, cells + 4, &cells[1] - 1 };
struct links { struct links *next; struct head *h; long (*fn) (long); u8 tail; } first, second = { &first, &other, 0, 1 };
struct links first = { &second, &head, 0, 2 };
struct flags { u32 a : 3, b : 17; long long c : 40; u8 d; } flags = { 5, 0x1abcd, -3, 9 };
double ratio = 1.5;
long long minus = -5;
u64 mask[2] = { 1ULL << 63, sizeof (struct head) };
long base = (long) 0x123456;
char room[300];
struct { char a; long long b; } pad = { 1, 2 };
const u16 prices[] = { 1999, 0x8001, 1 };
long at __attribute__ ((section (".own.at"))) = 0x55;
void *self = &self;
enum big { SMALL, HUGE_ = 0x100000000LL } big = HUGE_;
/* a table the linker's order makes: 28 bytes stand at 4, 32 at 32, and a double first asks 8 (one within asks 4) */
struct dish { int n; const char *name; int grams[4]; int (*eaten) (int); };
#define IN(s) __attribute__ ((used, section (s)))
static struct dish soup IN ("dishes") = { 1, "one" }, stew IN ("dishes") = { 2, "two" }, cake IN ("dishes") = { 3, "three" };
/* (two of each: their order is the compiler's own) */
static struct { double d; char c[4]; } lead1 IN ("doubles") = { 1 }, lead2 IN ("doubles") = { 2 };
static struct { int i; double d; } inner1 IN ("within") = { 1 }, inner2 IN ("within") = { 2 };
static struct { char c[33]; } eight1 IN ("eights") = { { 1 } }, eight2 IN ("eights") = { { 2 } };
