/* A letter that the names in gcc's object prove (doc/core/SPEC.md §15.56, letters-asked) and an object's size asked in the same unit: what c2r keeps of the proven calls and the program it reads a size of behind the shim are two things. While both had one name in c2r the unit fell, with no text.
   `franked` asks gcc for a town's first letter, which it has for a town in quotes: `riga` holds `stamp` and no `weigh_out`, a name that gcc can't know by itself, for it has an underscore. `postage` goes two ways that come to the same, by a town's letter and by its name: `valga` hands it one town in quotes and one of anybody's,
   so its code holds the names of both ways, nobody can say by them which town went which way, and the quoted one's answer is 0 too, though gcc's is 1. `sealed` has an assertion over the size of a box that nobody can say, so many bytes on as a function of the unit says. A post office's parcels, written from that idea alone; judged with
   object-sites-lettered.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-text: franked(sack, c"Riga".as_ptr() as *mut u8, true) */
/* c2r-text: postage(sack, c"Valga".as_ptr() as *mut u8) */
/* c2r-mutant: ck-text */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void too_full(void) __attribute__((__error__("the box is too full")));
int stamp(int, int), weigh_out(int, const char *), by_letter(int, int), by_name(int, const char *), sealed_by(void *, size);
void *shelf(int);
ALWAYS int franked(int sack, const char *town) { int cost; if (KNOWN(*town)) cost = stamp(sack, *town); else cost = weigh_out(sack, town); return cost * 2 + 1; }
ALWAYS int postage(int sack, const char *town) { int fee; if (KNOWN(*town)) fee = by_letter(sack, *town); else fee = by_name(sack, town); return fee + 4; }
ALWAYS int sealed(void *box, size n) { size room = __builtin_object_size(box, 0); if (KNOWN(n)) { if (room < n) too_full(); } return room < n ? -1 : sealed_by(box, n); }
int riga(int sack) { return franked(sack, "Riga"); }
int abroad(int sack, const char *town) { return franked(sack, town); }
int valga(int sack, const char *town) { int quoted = postage(sack, "Valga"); return quoted * 3 + postage(sack, town); }
static int slot(int k) { if (k > 2) return 4; return k; }
int third(int k) { char *box = shelf(k); int at; at = slot(k); return sealed(box + at, 24); }
