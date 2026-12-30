/* A static whose initializer gives a function pointer a number (doc/core/SPEC.md §15.80): a mark that no function has, never called. rustc takes no such value in a
   constant (E0080), so such a static is begun with pointers of no object in the functions' places and named by its own type. One that is aligned over its type has no such form:
   its C is the shim's (§15.39), its number a plain word. The keys of an organ and what each sounds. Arbace's own, EPL-1.0. */
/* c2r-statics: gilded */
/* c2r-text: static silent_stop */
/* c2r-text: static mut spare: c2r_rt::Image<*mut u8, Option< */
/* c2r-text: flute as *mut u8 */
/* c2r-text: a: 19200 as usize as *mut u8 */
/* c2r-mutant: fn-number */
/* c2r-mutant: fn-image */
typedef int pipe(int breath);
typedef void hush(void);
/* no pipe stands there: one key is broken, one is a coupler that others see to; no address has their numbers */
#define BROKEN ((void *) (3UL << 62 | 19))
#define COUPLER ((pipe *) -1L)
struct stop { const void *label; pipe *sounds; int feet; hush *closes; };
static void felt(void) { }
static int flute(int breath) { return breath * 3 - 1; }
static pipe *const tuned[3] = { flute, BROKEN, (pipe *)(void *) 6 };
struct stop organ[] = { { (void *) 5, (pipe *) 0x2071UL, 4, (hush *) 0 }, { 0, flute, 8, (hush *) 3 }, { 0, 0, 16, (hush *) -1L }, { BROKEN, COUPLER, 2, BROKEN } };
pipe *spare = BROKEN;
hush *shut = (hush *) 0x4b00; /* a number of type int */
const struct stop hymn = { .feet = 32, .closes = felt, .sounds = BROKEN, .label = BROKEN };

__attribute__((aligned(64))) struct stop gilded = { .sounds = BROKEN, .feet = 1 };
/* the only number stands in an arm that a constant chooses, in a structure in another */
static const struct { char row; struct stop s; } pedals[2] = { { 'g', { .feet = 5 } }, { 'c', { .feet = 6, .sounds = sizeof(long) == 8 ? BROKEN : flute } } };
unsigned long low_pedal(int i) { return (unsigned long) pedals[i].s.sounds + pedals[i].s.feet + pedals[i].row; }
unsigned long shut_at(void) { return (unsigned long) shut; }
unsigned long gold(void) { return (unsigned long) gilded.sounds + gilded.feet; }
/* a key's three numbers, one at a time */
unsigned long number(int key, char of) {
	const struct stop *s = key < 0 ? &hymn : organ + key;
	switch (of) { case 's': return (unsigned long) s->sounds; case 'c': return (unsigned long) s->closes; default: return (unsigned long) s->label; }
}
int broken(pipe *p) { return BROKEN == p; }
int play(int key, int breath) {
	pipe *p = organ[key].sounds;
	if (p == COUPLER) return -20;
	if (p == (pipe *) 0x2071) return -30;
	return p ? p(breath) : -10;
}
int tune(int breath) { return tuned[0](breath) + broken(tuned[1]) * 1000; }
unsigned long tuned_to(int i) { return (unsigned long) tuned[i]; }
/* the program's own, not an initializer's */
void rebuild(int key, long as) { organ[key].sounds = (pipe *) as; }
/* a number that is 0 after all: no function, the Rust's */
#define NTH(n) ((void *) (n))
static const struct stop silent_stop = { NTH(4), NTH(0), 1, (hush *) NTH(6 - 2 * 3) };
int silent(int n) { return silent_stop.feet * 1000 + (silent_stop.label == NTH(n)) + (silent_stop.sounds == 0) * 10 + (silent_stop.closes == 0) * 100; }
