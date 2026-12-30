/* Functions printed as Rust that ask the size of what their caller's pointer names, or whether an argument is a constant, called by functions that are left to C,
   here for an attribute (doc/core/SPEC.md §15.56). The Rust one takes a parameter more for each such question. The C calls it by an always_inline function of the source's
   own parameters, which asks gcc where the call stands and hands the answer on, so the C says what it always did. Before, it called the Rust one with the source's
   arguments alone, and that one read whatever lay in the other places. Judged with object-bytes-entry.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-left: from_c least_c const_c back_c who_c table_c low middle high once_c */
/* c2r-statics: ways */
/* c2r-mutant: entry-lies */
/* c2r-mutant: ra-before */
#define LEFT __attribute__((__zero_call_used_regs__("used")))
#define ALWAYS static inline __attribute__((__always_inline__))
typedef unsigned long size;
void use(void *);
void *get(size) __attribute__((__alloc_size__(1)));
int stops;

/* An always_inline function with a static is not copied into the C: the C calls the Rust's. gcc inlines it, so every answer is its call's. */
/* the object's bytes, by type 0: a copy past them is stopped */
ALWAYS int put(char *d, const char *s, size n)
{
	static int puts;
	puts++;
	size have = __builtin_object_size(d, 0), i;
	if (have != (size)-1 && have < n) { stops++; return -1; }
	for (i = 0; i < n; i++) d[i] = s[i];
	return (int)n;
}
/* the least of them, type 2: 0 where nobody knows, and then nothing is said */
ALWAYS int least(const char *d, size n)
{
	static int asked;
	asked++;
	size have = __builtin_object_size(d, 2);
	return have ? (have < n ? 1 : 2) : 3;
}
/* a plain static function: gcc may inline it or not, and the copies here are right either way */
static int fits(char *d, const char *s, size n)
{
	size have = __builtin_object_size(d, 0), i;
	if (have < n) { stops++; return -1; }
	for (i = 0; i < n; i++) d[i] = s[i];
	return (int)n;
}
/* a constant or not */
ALWAYS int kind(const char *d, size n)
{
	static int calls;
	calls++;
	if (__builtin_constant_p(n)) return 100 + calls;
	return (__builtin_object_size(d, 1) < n ? 200 : 300) + calls;
}
/* what the running program knows, behind a pointer that is stepped back */
ALWAYS long rest(const char *d, int by, size n)
{
	static int asked;
	asked++;
	d -= by;
	size left = __builtin_dynamic_object_size(d, 0);
	return left < n ? -(long)left : (long)left;
}
/* and its return address beside */
static __attribute__((__noinline__)) const void *mark(const void *p) { return p; }
static inline int who(char *d, size n)
{
	const void *at = __builtin_return_address(0);
	size have = __builtin_object_size(d, 0);
	if (mark(at) == 0) return -1;
	return have != (size)-1 && have < n ? 10 : 20;
}
/* the same, not inline: the address it returns to is its own */
static int back_at(char *d, size n)
{
	static int met;
	const void *at = __builtin_return_address(0);
	size have = __builtin_object_size(d, 0);
	if (mark(at) == 0) return -1;
	return (have != (size)-1 && have < n ? 10 : 20) + met++;
}
/* one whose address is taken asks for no parameter more */
static int behind(char *d, size n)
{
	size have = __builtin_object_size(d, 0);
	return have != (size)-1 && have < n ? 1 : 2;
}
static int (*const ways[2])(char *, size) = { behind, 0 };
int (*way(void))(char *, size) { return behind; }

LEFT int from_c(char *out, const char *s, size n) { char b[64]; int r = put(b, s, n); use(b); out[0] = b[0]; return r + put(out, s, 3); }
LEFT int least_c(size n) { char b[8]; use(b); return least(b, n) * 10 + fits(b, "abcdefg", 8) + b[1]; }
LEFT int const_c(const char *p, size n) { return kind(p, n) + kind(p, 5); }
LEFT long back_c(size n) { char b[16]; char *p = get(20 + n); use(b); return rest(b + 3, (int)n & 3, n) * 1000 + rest(p + 6, (int)n & 3, 25); }
LEFT int who_c(size n) { char b[16]; use(b); return who(b, n) + 100 * back_at(b, n); }
/* known only two calls up, where the object stands */
struct pair { char left[4], right[12]; };
LEFT ALWAYS int low(char *p, const char *s, size n) { return put(p, s, n) * 10 + least(p, n); }
LEFT ALWAYS int middle(struct pair *p, const char *s, size n) { return low(p->right, s, n); }
LEFT int high(const char *s, size n) { struct pair p; int r = middle(&p, s, n); use(&p); return r; }
/* an argument that does something does it once */
LEFT int once_c(char *out, const char *s, size n) { char *p = out; int r = put(p++, s, 1) + put(p++, s++, 1) + kind(s, n++) + kind(p, 7); return r * 100 + (int)(p - out) * 10 + (int)n; }
LEFT int table_c(char *p, size n) { return ways[n & 1] ? ways[n & 1](p, n) + behind(p, n) : -5; }

int from_rust(char *out, const char *s, size n) { char b[8]; int r = put(b, s, n); use(b); out[0] = b[0]; return r; }
int least_rust(size n) { char b[8]; use(b); return least(b, n) * 10 + fits(b, "abcdefg", 8) + b[1]; }
int const_rust(size n) { char b[8]; use(b); return kind(b, 4) + kind(b, n); }
long back_rust(size n) { char b[16]; char *p = get(20 + n); use(b); return rest(b + 3, (int)n & 3, n) * 1000 + rest(p + 6, (int)n & 3, 25); }
int who_rust(size n) { char b[8]; use(b); return who(b, n) + 100 * back_at(b, 7) + 1000 * back_at(b, 8); }
