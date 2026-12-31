/* The header of porter.c, for the shared crate at opt-level 2 (doc/core/SPEC.md §15.43). Arbace's own, EPL-1.0.
   Each of these has no word about inlining in the Rust and calls something that rustc's MIR inliner doesn't put in: a division that may fail (c2r_rt's helper, which panics), or a function of
   another unit's. rustc then puts the function itself in early only under -Zcross-crate-inline-threshold=always; without it LLVM decides, by its own weights. */
#ifndef WAGON_H
#define WAGON_H
struct wagon { int load, crates, axle; unsigned int wear; };
extern int wagon_note(const struct wagon *w, int what);
extern void wagon_stop(const struct wagon *w) __attribute__((__noreturn__));

/* a division by a number that only the caller knows: one, and two */
static inline int wagon_each(const struct wagon *w, int hands) { return w->load / hands; }
static inline int wagon_share(const struct wagon *w, int hands) { return w->load / hands + w->crates % hands; }
/* a way out, and behind it another unit's function: once, and twice */
static inline int wagon_hitch(struct wagon *w, int by)
{
	int said;
	if (w->axle < by) return 0;
	w->load += by;
	said = wagon_note(w, by * 3 + w->wear);
	return said ^ w->load;
}
static inline int wagon_tip(struct wagon *w, int by)
{
	if (!w->load) return -1;
	wagon_note(w, by);
	w->load = 0;
	return wagon_note(w, w->crates);
}
#endif
