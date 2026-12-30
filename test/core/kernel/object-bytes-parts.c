/* The bytes of a part of an object nobody knows, asked where a tile is laid on a wall or taken from a heap, and an assertion, `cracked`, that they decide (doc/core/SPEC.md §15.83): the closest part has its own bytes, less the steps that the running program made in it, and the whole is unknown, in both compilers: the assertion fails nowhere, and none is
   left open. Where a tile finds less room than it needs, that is told while the program runs. Judged with object-bytes-parts.main.c. Arbace's own, EPL-1.0. */
/* c2r-told: ok, whole; 1 assertion that c2r reads gcc doesn't know the number of: no object says so; 1 trap where a call of assertions would stand */
/* c2r-mutant: os-index */
/* c2r-mutant: run-stepped */
/* c2r-mutant: run-whole */
/* c2r-mutant: os-part */
/* c2r-mutant-refused: an assertion c2r cannot decide: the call of cracked under a condition that asks __builtin_constant_p, where gcc inlines rests */
typedef unsigned long bytes;
struct tile { short edge[2], glaze; };
struct wall { char owner[10]; long paid; short mortar[45]; int hooks; const char *deed; };
struct yard { int gate; struct tile heap[8]; long swept; struct wall *wall; };
extern struct yard yards;       /* the first of several, and `street` bytes on stands ours */
extern long street;
void cracked(void) __attribute__((__error__("a tile on too small a place")));
void no_room(bytes wanted, bytes room);

#define CLOSEST(at) __builtin_dynamic_object_size(at, 1)
#define WHOLE(at) __builtin_dynamic_object_size(at, 0)
static inline __attribute__((__always_inline__)) void rests(bytes part, bytes whole, bytes tile) { if (__builtin_constant_p(tile) && ((__builtin_constant_p(part - tile) && part < tile) || (__builtin_constant_p(whole - tile) && whole < tile))) cracked(); }
#define LAY(tile, place, many) ({ const bytes there_ = CLOSEST(place); \
	rests(there_, WHOLE(place), many); rests(CLOSEST(tile), WHOLE(tile), many); \
	if (there_ != ~0ul && there_ < (many)) no_room(many, there_); else __builtin_memcpy(place, tile, many); })

static inline struct tile *our_heap(void) { return ({ unsigned long ours = (unsigned long)&yards; ours += street; (struct yard *)ours; })->heap; }

int reglazed(int glaze) { struct tile t, *heap = our_heap(); LAY(&heap[6], &t, sizeof t); t.glaze -= glaze; LAY(&t, &heap[1], sizeof t); return heap[1].glaze * heap[1].edge[1]; }
int a_row(const struct yard *y, struct wall *w, int first, int past)
{
	struct tile *up = (struct tile *)w->mortar;
	int edges = 0;
	while (first < past) { LAY(y->heap + 4, &up[first], sizeof(struct tile)); edges ^= up[first].edge[0] + first; first++; }
	return edges;
}
long signed_for(struct yard *y) { char *owner = y->wall->owner; LAY(y->wall->deed, owner, 10); return owner[9] - y->wall->paid; }
void asked(long *told, struct yard *y, int k)
{
	struct tile *on = (struct tile *)&y->wall->mortar[15], *heap = y->heap;
	*told++ = CLOSEST(heap + k); *told++ = CLOSEST(&heap[k]);
	*told++ = __builtin_object_size(&heap[5], 1); *told++ = __builtin_object_size(&heap[5], 0); *told++ = __builtin_object_size(&heap[5].edge[1], 1);
	*told++ = __builtin_object_size(&heap[11], 1); *told++ = __builtin_object_size(&on[4], 1);
}
static inline __attribute__((__always_inline__)) long filled(struct wall *w, const struct tile *with, long *behind, int many)
{
	struct tile *up = (struct tile *)w->mortar;
	for (int k = 0; k < many; k++) { behind[k] = WHOLE(&up[k]); LAY(with, &up[k], sizeof *with); }
	return w->mortar[4];
}
long new_wall(const struct tile *with, long *behind, int many) { struct wall w = { "nobody", 12 }; filled(&w, with, behind, many); return w.mortar[7] + w.hooks + w.paid; }
long old_wall(struct yard *y, long *behind, int many) { return filled(y->wall, y->heap, behind, many); }
