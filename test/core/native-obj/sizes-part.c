/* Our own writing (small-c-1231, small-c2-1231): the bytes behind a member of a structure whose pointer an inline function is handed: at most the member's own, whatever is known of the rest,
 * and the member's own where nothing is. The bound was dropped.
 * nobj-regs: body
 * nobj-mutant: sizes-whole
 */
typedef unsigned long ul;
#define ASK static inline __attribute__((always_inline, gnu_inline)) ul
struct crate { char label[8]; int weights[8]; char seal[5]; long tare; };
struct cart { long wheel; struct crate c[2]; };
struct cart cart;
extern struct crate *found(void);
ASK label(struct crate *p) { return __builtin_object_size(p->label, 1); }
ASK weights(struct crate *p) { return __builtin_object_size(p->weights, 1); }
ASK seal(struct crate *p) { return __builtin_dynamic_object_size(p->seal, 1); }
ASK within(struct crate *p) { return __builtin_object_size(&p->weights[3], 1); }
ASK whole(struct crate *p) { return __builtin_object_size(p->weights, 0); }
ASK least(struct crate *p) { return __builtin_object_size(p->seal, 3); }
ASK all(struct crate *p) { return label(p) + 1000 * (weights(p) + 1000 * (seal(p) + 1000 * within(p))); }
ul parts(void) { struct crate c; __asm__ volatile("" : : "r"(&c) : "memory"); return all(&c); }
ul parts_global(void) { return all(&cart.c[1]); }
ul parts_unknown(void) { return all(found()); }
ul parts_label(void) { return label(found()); }
ul parts_seal(void) { return seal(found()); }
ul part_whole(void) { return whole(&cart.c[0]); }
ul part_whole_unknown(void) { return whole(found()); }
ul part_least(void) { return least(&cart.c[1]); }
/* (the member of an element further on, `p[1].label`: nothing is left of a single object there) */
ASK further(struct crate *p) { return __builtin_object_size(p[1].label, 1) + 1000 * __builtin_object_size(p[1].weights, 0) + 1000000 * __builtin_object_size(p[0].seal, 1); }
ASK further_label(struct crate *p) { return __builtin_object_size(p[1].label, 1); }
ul part_further(void) { return further(&cart.c[0]); }
ul part_further_none(void) { return further(&cart.c[1]); }
ul part_further_single(void) { struct crate c; __asm__ volatile("" : : "r"(&c) : "memory"); return further(&c); }
ul part_further_unknown(void) { return further_label(found()); }
/* (fewer bytes behind the pointer than the member has) */
ul part_short(void) { static char few[12]; return weights((struct crate *)few) + 100 * label((struct crate *)few); }
