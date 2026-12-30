/* kflags-1226 (doc/core/SPEC.md §15.45; doc/core/KERNEL-RUST-RULES.md, T5): the addresses of two objects defined elsewhere, compared. The linker's script may give
   two names one address, or a table no element between its ends; gcc compares them, rustc knows that two objects have two addresses. The kernel's: jiffies and
   jiffies_64, const_current_task and current_task, one symbol under two names in vmlinux.lds.S; a table's ends declared as single objects. Its
   __start_x[] and __stop_x[], arrays of no length, rustc compares as gcc does. The harness makes first and same one, and none and none_end.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-text: arr_first as *mut thing as usize == &raw mut arr_end as *mut thing as usize */
/* c2r-mutant: twins */
struct thing { long a, b; };
extern struct thing first, same, other, none, none_end, few, few_end, arr_first[], arr_end[];
int one(void) { return &first == &same; }
int two(void) { return &first != &other; }
int numbers(void) { return (unsigned long) &first == (unsigned long) &same; }
static inline int is(const struct thing *p, const struct thing *q) { return p == q; }
int inlined(void) { return is(&first, &same) + 2 * is(&first, &other); }
int member(void) { return &first.a == &same.a; }
/* a table between two names, one empty */
long sum_none(void) { long n = 0; struct thing *p; for (p = &none; p != &none_end; p++) n += p->a; return n; }
long sum_few(void) { long n = 0; struct thing *p; for (p = &few; p != &few_end; p++) n += p->a; return n; }
int arrays(void) { return arr_first == arr_end; }
/* one of them unknown: nothing to hide */
int which(struct thing *p) { return p == &first ? 1 : p == &other ? 2 : 0; }
