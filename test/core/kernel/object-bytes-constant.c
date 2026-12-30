/* The bytes of a part behind a const pointer to an object at a fixed address (doc/core/SPEC.md §15.56). gcc's front end puts the address in the pointer's place, so the
   part is what is left of the array the address is of, as if it were written there; c2r took the pointer for one kept in a local, whose element's member ends where
   it ends, a check that stops a program that is right. A pointer that is not const, or volatile, or to the stack, or in an array, or given by a parameter,
   is one kept still. Judged with object-bytes-constant.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-constant */
#define ALWAYS static inline __attribute__((__always_inline__))
#define PART(p) ((long)__builtin_object_size(p, 1))
typedef unsigned long size;
struct stamp { char mark[5]; char pad; short day; };
struct album { long pages; struct stamp stamps[3]; long price; };
static struct stamp sheet[4];
static struct album album;
struct stamp shown[2];
static struct stamp *const first = sheet, *moving = sheet;
ALWAYS long inlined(struct stamp *const s) { return PART(s->mark); }

void kept(long *a, struct stamp *outside, int k)
{
	struct stamp *plain = sheet, *const other = outside, *const picked = k ? sheet : shown;
	struct stamp *const several[2] = { sheet, sheet + 1 };
	struct stamp on_stack[4], *const local = on_stack;
	__asm__ volatile("" : : "r"(on_stack) : "memory");
	a[0] = PART(plain->mark); a[1] = PART(other->mark); a[2] = PART(picked->mark); a[3] = PART(several[0]->mark); a[4] = PART(local->mark); a[5] = PART(moving->mark); a[6] = inlined(sheet);
}
void constant(long *a)
{
	struct stamp *const s = sheet, *const next = s + 1, *const seen = shown;
	struct album *const book = &album;
	static struct stamp *const lasting = &sheet[2];
	void *const bare = sheet;
	a[0] = PART(s->mark); a[1] = PART(next->mark); a[2] = PART(seen->mark); a[3] = PART(book->stamps->mark); a[4] = PART(book->stamps[1].mark); a[5] = PART(lasting->mark);
	a[6] = PART(((struct stamp *)bare)->mark); a[7] = PART(first->mark); a[8] = PART(&s->day); a[9] = PART(s[3].mark); a[10] = PART(({ s; })->mark);
}
int stick(const char *from, int n) { struct stamp *const s = sheet; long room = PART(s->mark); if (room != -1 && room < n) return -1; __builtin_memcpy(s->mark, from, n); return sheet[1].mark[1]; }
