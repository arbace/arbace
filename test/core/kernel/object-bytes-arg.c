/* The bytes of a parameter's own object, `&n`, of a scalar, a pointer, a structure or a union and its members, and of a string moved on
   (doc/core/SPEC.md §15.56): gcc 15.2 knows each at -O2. c2r took each for unknown and left the check out without a word. Of a structure that ends in
   an array with no bound gcc says nothing where it is a parameter, nor does c2r. Each check stops the program at the first byte too many.
   Judged with object-bytes-arg.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: os-arg */
/* c2r-mutant: os-past */
#define ALWAYS static inline __attribute__((__always_inline__))
#define WHOLE(p) __builtin_object_size(p, 0)
#define PART(p) __builtin_dynamic_object_size(p, 1)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__, __cold__));
void use(void *);
struct pair { int low; char tag[6]; };
union word { long whole; char bytes[3]; };
struct open { int n; char more[]; };

ALWAYS void clear(void *p, size n) { if (WHOLE(p) < n) stop(WHOLE(p), n); __builtin_memset(p, 0, n); }
ALWAYS void clear_on(void *p, size n) { clear((char *)p + 1, n); }
ALWAYS void clear_part(char *p, size n) { if (PART(p) != (size)-1 && PART(p) < n) stop(PART(p), n); __builtin_memset(p, 0, n); }

int number(int v, size n) { clear(&v, n); return v; }
int number_on(int v, size n) { clear_on(&v, n); return v; }
int pointer(char *v, size n) { clear(&v, n); return v != 0; }
int letter(char v, size n) { clear_part(&v, n); return v; }
int record(struct pair v, size n) { clear(&v, n); return v.low + v.tag[5]; }
int member(struct pair v, size n) { clear_part(v.tag + 1, n); return v.tag[0] + v.tag[5]; }
int either(union word v, size n) { clear(&v, n); return (int)v.whole; }
/* the first bytes of a string the last of which are there */
ALWAYS int last(const char *text, size n) { if (PART(text) < n) stop(PART(text), n); return text[n - 1]; }
int text(size n) { return last((char *)"abcdef" + 2, n); }
void answers(size *a, int v, struct pair r, struct open o)
{
	use(&v); use(&r); use(&o);
	a[0] = WHOLE(&v); a[1] = PART(&v); a[2] = WHOLE((char *)&v + 3); a[3] = PART(r.tag); a[4] = WHOLE(r.tag); a[5] = PART(&r);
	a[6] = WHOLE(&o); a[7] = PART(&o.n); a[8] = WHOLE(&a); a[9] = PART("text"); a[10] = PART((char *)"text" + 5); a[11] = PART((char *)"text" + 9);
}
