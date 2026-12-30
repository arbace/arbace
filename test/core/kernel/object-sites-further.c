/* A size asked some bytes behind a pointer that is a parameter (doc/core/SPEC.md §15.55): what the text works out of the number handed over, less those bytes. `noted` has a body of its own, takes
   the size of its locker as a parameter more and hands what is left behind the hooks to `whole`: for a locker from a list, whose size nobody knows, and for the unit's own, 28 bytes of 48.
   `door` comes to the same assertion for an array of its own, past a question that gcc may answer otherwise than the text. gcc 15.2 drops each call and every function is printed. Under the
   mutant nothing is said of a size behind a parameter's, and `whole` is refused. A row of lockers and their notes. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-mutant: text-less */
void torn(void) __attribute__((__error__("the note is shorter than what is read")));
int ask(int);
struct locker { long number; short hooks[6]; char note[28]; };
struct locker own = { 12, { 1, 0, 1, 1 }, "back on monday, ask for ann" };

/* N letters are read where there is room for ROOM */
static inline __attribute__((__always_inline__)) void whole(unsigned long room, unsigned long n) { if (__builtin_constant_p(n) && room < n) torn(); }
/* the words of a note of N letters, counted from its end */
static inline __attribute__((__always_inline__)) int words(const char *note, unsigned long n)
{
	int count = 0, inside = 0;
	whole(__builtin_object_size(note, 0), n);
	for (const char *at = note + n; at != note; ) {
		const int letter = *--at > ' ';
		count += letter & !inside;
		inside = letter;
	}
	return count;
}
/* long enough, and called twice, that gcc keeps a body of it: what hangs in a locker, hook by hook, and the words of its note */
static int noted(const struct locker *l)
{
	int sum = words((const char *)l + 20, 28) * 10;
	for (int i = 0; i < 6; i++) {
		if (l->hooks[i] == 0) { sum += ask(i); continue; }
		if (l->hooks[i] > 4) sum -= ask(l->hooks[i]) * 3;
		else if (l->hooks[i] < 0) sum ^= ask(-l->hooks[i]) + 1;
		else sum += l->hooks[i] * ask(i + 7);
		if (sum > 900) sum = ask(sum) % 900;
	}
	if (l->number % 3 == 1) sum += ask(l->number / 3) * 2;
	if (l->number % 5 == 2) sum -= ask(l->number / 5) + 4;
	return sum;
}
/* a corridor's lockers, by its list of them: what lies behind such a pointer nobody here knows */
struct corridor { int doors; const struct locker *at[3]; };
int visited(const struct corridor *c) { int sum = c->doors; for (int i = 0; i < c->doors; i++) sum += noted(c->at[i]) * (i + 1); return sum; }
int home(void) { own.hooks[0]++; return noted(&own) - own.hooks[2]; }
/* the sign at the door: a letter of it where gcc knows which, else the words of its first line */
static inline __attribute__((__always_inline__)) int sign_read(const char *sign, int letter)
{
	if (__builtin_constant_p(letter)) return sign[letter];
	return words(sign, 12);
}
int door(int day)
{
	char sign[16] = "open  today";
	int letter = 2;
	sign[ask(day) % 12] = ' ';
	if (day > 6) letter = ask(day - 6);
	return sign_read(sign, letter) + letter;
}
