/* The bytes behind a pointer that is one of two by a condition of the running program's, `k ? p : q` or two writes, a member beside an array among them (doc/core/SPEC.md §15.83): to
   __builtin_object_size the most of both, to __builtin_dynamic_object_size those of the one it is. Judged with object-bytes-arms.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-arms */
/* c2r-mutant: run-arms */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
struct seed { int kind; char latin[16]; char common[9]; int year; };
struct bed { struct seed *first; struct seed own; int wet; };
void *soil(size n) __attribute__((alloc_size(1)));
void short_of(size room, size n);
void sow(void *to, size n);
extern struct seed spare;
extern int rain;
static char tag[7];

ALWAYS int plant(char *to, size n)
{
	size room = __builtin_dynamic_object_size(to, 1);
	if (room != (size)-1 && room < n) { short_of(room, n); return 1; }
	sow(to, n);
	return 0;
}
ALWAYS int plant_whole(char *to, size n)
{
	size room = __builtin_dynamic_object_size(to, 0);
	if (room != (size)-1 && room < n) { short_of(room, n); return 1; }
	sow(to, n);
	return 0;
}
ALWAYS long part(const char *p) { return __builtin_object_size(p, 1); }
ALWAYS size back(char *to) { return __builtin_dynamic_object_size(to - 2, 0); }

int by_arms(struct seed *s, int k, size n) { return plant(k ? s->latin : tag, n); }
int by_writes(struct seed *s, int k, size n) { char *p; if (k) p = s->latin; else p = tag; return plant(p, n); }
int kept(struct seed *s, int k, size n) { char *p = k > 2 && n ? s->common : s->latin; k = rain; return plant(p, n) + k; }
int three(struct seed *s, int k, int j, size n) { return plant(k ? s->latin : !j ? tag : s->common, n); }
int objects(int k, size n) { return plant_whole(k ? spare.common : tag, n); }
int blocks(int k, size n) { char *a = soil(n + 8), *b = soil(40); return plant_whole(k ? a : b, n + 16); }
int in_bed(struct bed *b, int k, size n) { struct seed *s = b->first; return plant(k ? b->own.common : s->latin, n); }
size behind(int k) { char own[24]; sow(own, 24); return back(k ? own + 4 : spare.latin); }
void sizes(long *a, struct seed *s, struct seed *t, char *u, int k)
{
	char *p;
	a[0] = 0; a[1] = part(k ? s->latin : tag);
	a[2] = __builtin_dynamic_object_size(k ? s->latin : u, 1); a[3] = __builtin_dynamic_object_size(k ? s->latin : 0, 1);
	a[4] = __builtin_dynamic_object_size((k ? s->latin : tag) + 2, 1); a[5] = __builtin_dynamic_object_size(k ? s : t, 0);
	a[6] = __builtin_dynamic_object_size(rain++ ? s->latin : tag, 1); a[7] = __builtin_dynamic_object_size(k ? "sage" : s->common, 1);
	p = tag;
	if (k) p = t->common;
	a[8] = part(p); a[9] = __builtin_dynamic_object_size(p, 1); a[10] = __builtin_dynamic_object_size(k ? s->latin : tag, 2);
}
