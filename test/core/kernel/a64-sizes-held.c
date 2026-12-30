/* The objects of the static storage held against gcc's own by their bytes (doc/core/SPEC.md §15.55): a list of programmes whose songs are an array of no size, ended by an entry of nothing, two blocks' statics of one name, two more of which gcc keeps one, one under
   an asm label, one aligned past its type, one that only its declaration's elements make long. Printed a song
   short (the control), `spring` is refused for its size, and the C shim holds it. Arbace's own, EPL-1.0. */
/* c2r-gcc-object: a64-sizes-held.o */
/* c2r-flags: -O2 */
/* c2r-mutant-shim: flex-empty c2r-statics: spring */
/* c2r-mutant-says: flex-empty in C: the static spring: gcc's object has 64 bytes, the text 48 */
struct song { const char *title; int bars; };
struct evening { long year; char hall; struct song songs[]; };
static struct evening spring = { 1899, 'a', { { "Dawn", 32 }, { "Mill", 48 }, { } } };
static struct evening autumn = { 1901, 'b', { { "Rain", 16 } } };
static struct evening closed = { 1902, 'c' };
static int keys[] = { 3, 1, 4, 1, 5 };
static short pedals[7] = { 2 };
static int renamed[3] __asm__("organ_stops") = { 8, 4, 2 };
static char line[] __attribute__((__aligned__(32))) = "a line of its own";
int first(int n) { static int seen[4] = { 1 }; return seen[n & 3] += n; }
int second(int n) { static long seen = 7; seen += n; return (int)seen; }
int longest(void) { int best = 0; autumn.songs[0].bars++; for (struct song *s = spring.songs; s->title; s++) if (s->bars > best) best = s->bars; return best + autumn.songs[0].bars + (int)closed.year; }
int named(int n) { return renamed[n % 3]++; }
int rows(int n) { pedals[n % 7]++; return keys[n % 5]++ + pedals[2]; }
int wide(int n) { line[n & 7]++; return line[0]; }
/* (gcc reads the first one's number and leaves it out: the object has one `marks` of the two, and which one nobody says) */
int near(int n) { static const int marks[2] = { 5, 9 }; return n + marks[1]; }
int far(int n) { static const int marks[5] = { 2, 3, 5, 7, 11 }; return marks[(unsigned)n % 5]; }
