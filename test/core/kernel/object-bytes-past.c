/* The bytes behind a pointer that is moved on, by a constant, from the place it was given (doc/core/SPEC.md §15.56): the whole object's and its closest
   part's, each less the bytes passed; and the same of a parameter that one always_inline function hands to the next moved on, or by a local copy. gcc 15.2
   knows them at -O2. c2r took each for unknown and left the check out without a word. Each check beside a write stops the program at the first byte
   too many; behind a pointer nobody knows it stops nothing. Judged with object-bytes-past.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: os-past */
/* c2r-mutant: os-params */
/* c2r-mutant: os-less */
#define ALWAYS static inline __attribute__((__always_inline__))
#define WHOLE(p) __builtin_object_size(p, 0)
#define PART(p) __builtin_object_size(p, 1)
#define LEAST(p) __builtin_object_size(p, 2)
#define LEAST_PART(p) __builtin_dynamic_object_size(p, 3)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__, __cold__));
void use(void *);
struct frame { short kind; char head[6]; int words[3]; char rest[9]; };
struct frame shared;
int table[5];

ALWAYS void clear(void *p, size n)
{
	const size have = WHOLE(p);
	if (have != (size)-1 && have < n) stop(have, n);
	__builtin_memset(p, 0, n);
}
ALWAYS void clear_body(void *p, size n) { clear((char *)p + 8, n); }
ALWAYS void clear_copied(void *p, size n) { char *at = p; clear(at + 2, n); }
ALWAYS void clear_deep(int *p, size n) { clear_body(p + 1, n); }
ALWAYS void clear_part(char *p, size n) { if (PART(p) < n) stop(PART(p), n); __builtin_memset(p, 0, n); }
ALWAYS void clear_tail(char *p, size n) { clear_part(p + 4, n); }

int body(size n) { shared.rest[8] = 5; clear_body(&shared, n); return shared.rest[8]; }
int copied(size n) { char b[8] = "1234567"; clear_copied(b, n); return b[1] + b[7]; }
int deep(size n) { table[4] = 7; clear_deep(table, n); return table[4]; }
int tail(size n) { struct frame v = { 1, "abcde", { 6 } }; clear_tail(v.head, n); use(&v); return v.head[3] + v.words[0]; }
int moved(size n) { char b[8] = "1234567"; char *p = b + 3; clear_part(p + 1, n); return b[7] + b[3]; }
void any(char *p, size n) { clear_body(p, n); clear_tail(p, n); }

/* the least a pointer has: 0 where nobody knows it, however far it is moved on */
ALWAYS size least(void *p) { return LEAST(p) * 100 + LEAST_PART(p); }
ALWAYS size least_on(void *p) { return least((char *)p + 3); }
size least_of(int i, char *p) { struct frame v; use(&v); return i ? least_on(v.head) : least_on(p); }

void answers(size *a)
{
	struct frame v;
	char grid[3][5];
	use(&v); use(grid);
	a[0] = WHOLE((char *)&v + 6); a[1] = PART((char *)&v + 6); a[2] = PART(v.head + 2); a[3] = WHOLE(v.head + 2); a[4] = PART((char *)v.head + 9);
	a[5] = PART(&v.words[1] + 1); a[6] = PART(grid[1] + 1); a[7] = PART(&grid[1][1] + 1); a[8] = LEAST_PART(v.head); a[9] = LEAST_PART(v.head + 1);
	a[10] = PART(table + 2); a[11] = WHOLE((char *)(table + 2) + 1); a[12] = PART(&v + 1); a[13] = PART(v.head + 0); a[14] = PART((char *)"seven77" + 3);
	a[15] = PART(shared.rest + 4);
}
