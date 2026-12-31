/* Calls and names of functions of GNU's attribute `error` or `warning` in the Rust's text wherever it has them, whatever c2r calls the place or the function there, beside gcc 15.2's object, which names none but `applaud` (doc/core/SPEC.md §15.55). A theatre, where nobody but the actors speaks. The body of the weak `prologue`, `pull`, printed once a rope,
   `light`, a const generic, `bar`, nested in `interval`, and `super`, which Rust can't call so, and `whisper`, whose symbol is `hush`; and, in no function's text, the initializers of `acts`, `last`, `word` and the static `cues` of `entrance`. `self` and `bra$vo` have other names in the Rust. No call: the member `hush` of a script, and the parameter of `speak`. The address of `applaud` lies in the data of both, `claque`, which is no call and no line; `gallery`'s call of it is the Rust's alone.
   The mutants pass over c2r's own names, over what is no function, or over a function that has another name; take `applaud`'s name in the object for calls enough; or its address there for a call, and the object for another unit's. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-prompter.o */
/* c2r-accepted: acts hush unnamed 2 0 */
/* c2r-accepted: bar bra$vo unnamed 1 0 */
/* c2r-accepted: c2r_static_entrance__cues self unnamed 1 0 */
/* c2r-accepted: gallery applaud unnamed 1 0 */
/* c2r-accepted: last self unnamed 1 0 */
/* c2r-accepted: light self unnamed 1 0 */
/* c2r-accepted: prologue hush unnamed 1 0 */
/* c2r-accepted: pull hush unnamed 2 0 */
/* c2r-accepted: super whisper unnamed 1 0 */
/* c2r-accepted: word bra$vo unnamed 1 0 */
/* c2r-says: ok, told: 12 calls of 5 error or warning functions in the text that gcc's object doesn't make by that name */
/* c2r-mutant: unnamed-inline */
/* c2r-mutant: unnamed-statics */
/* c2r-mutant: unnamed-renamed */
/* c2r-mutant: unnamed-taken */
/* c2r-mutant: accepted-taken */
typedef void line(void);
void hush(void) __attribute__((__error__("nobody speaks here")));
void self(void) __attribute__((__warning__("an actor speaks to themself")));
void bra$vo(void) __attribute__((__error__("too early")));
void applaud(void) __attribute__((__error__("not before the curtain")));
extern void whisper(void) __asm__("hush");
int say(long);
int hand(const void *);
struct script { int page; line *hush; };
static line *const acts[] = { hush, 0, hush };
static const struct script last = { .page = 9, .hush = self };
static const unsigned long word = (unsigned long)bra$vo;
line *claque = applaud;
int gallery(long page) { if (page > 20) return 0; if (page > 30) applaud(); return say(page + __builtin_constant_p(page)); }
static int curtain, lamp;
__attribute__((__weak__)) int prologue(long page) { if (page > 20) return 0; if (page > 30) hush(); return say(page); }
static inline __attribute__((__always_inline__)) int pull(const int *rope, long page)
{
	if (page > 20) return 0;
	__asm__ volatile("/* %c0 */" :: "S"(rope));
	if (page > 30) hush();
	return say(page);
}
int act(long page) { return pull(&curtain, page) + pull(&lamp, page); }
static inline __attribute__((__always_inline__)) int light(int lamp, long page)
{
	if (page > 20) return 0;
	__asm__ volatile("/* %0 */" :: "i"(lamp));
	if (page > 30) self();
	return say(page);
}
int scene(long page) { return light(3, page) + light(4, page); }
int interval(long page)
{
	int bar(long glass) { if (glass > 20) return 0; if (glass > 30) bra$vo(); return say(glass); }
	return bar(page) + bar(page + 1);
}
int super(long page) { if (page > 20) return 0; if (page > 30) whisper(); return say(page); }
int entrance(long page)
{
	static line *const cues[2] = { self, 0 };
	if (page > 20) return 0;
	if (page > 30) acts[page & 1]();
	if (page > 40) cues[page & 1]();
	if (page > 50) say(word);
	return page > 60 ? hand(&last) : say(page);
}
int speak(const struct script *script, int hush) { if (script->hush) script->hush(); return say(hush); }
