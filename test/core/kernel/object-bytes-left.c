/* An always_inline function that is left to C, here for its attribute, and asks the size of an object its caller knows (doc/core/SPEC.md §15.56). gcc
   inlines it and answers with the caller's object; compiled alone, in the C beside the Rust, it knows none, so a check in it never stopped anything, with
   nothing said. The caller is refused by name, or goes to C with it, and so does whoever hands that caller an object. Where nobody knows the
   size, a parameter's or behind a function pointer, the call stays. Judged with object-bytes-left.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-left: room twice eight nine on_shelf */
/* c2r-mutant: os-left */
#define ALWAYS static inline __attribute__((__always_inline__))
typedef unsigned long size;
void use(void *);
char shelf[20];

/* what is left of the object behind n bytes, 1000 where nobody knows */
__attribute__((__zero_call_used_regs__("used"))) ALWAYS size room(const void *p, size n)
{
	size have = __builtin_dynamic_object_size(p, 0);
	if (have == (size)-1) return 1000;
	return have < n ? 0 : have - n;
}
ALWAYS size twice(const void *p, size n) { return room(p, 2 * n); }
size eight(size n) { char b[8]; use(b); return room(b, n); }
size nine(size n) { char b[9]; use(b); return twice(b, n) + 1; }
size on_shelf(size n) { return twice(shelf + 4, n); }
size stranger(const char *p, size n) { return room(p, n) + *p; }
size (*volatile way)(const void *, size) = room;
size by_pointer(size n) { return way(shelf, n); }
