/* kflags-1226 (doc/core/SPEC.md §15.43; doc/core/KERNEL-RUST-RULES.md, T3): a compound literal stored through a pointer writes the whole object, its padding zero
   (-fzero-init-padding-bits=all), where Rust's store writes the members and leaves the padding as it was: a key compared or hashed by its bytes, or a structure
   copied to a user. The kernel's macros that store one: spin_lock_init and its kin (`*(l) = __SPIN_LOCK_UNLOCKED(l)`), INIT_WORK's data, `*p = (struct s){ .. }`.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: literal-pad */
struct key { char c; int i; short s; };
struct in { short s; struct key k; char end; };
struct two { struct key a, b; };
struct full { int a, b; };
struct key glob;
void given(struct key *p, int i) { *p = (struct key){ .c = 1, .i = i }; }
void zero(struct key *p) { *p = (struct key){0}; }
void inner(struct in *p) { *p = (struct in){ .s = 2, .k = { 3, 4, 5 }, .end = 6 }; }
void stepped(struct key **p) { *(*p)++ = (struct key){ .s = 7 }; }
void member(struct two *t, int i) { t[i].b = (struct key){ .c = 8 }; }
void named(int i) { glob = (struct key){ .i = i }; }
int chosen(int c, struct key *p) { if (c) *p = (struct key){ .c = 9 }; else p->i = 1; return p->i; }
void full(struct full *p) { *p = (struct full){ 1, 2 }; }
