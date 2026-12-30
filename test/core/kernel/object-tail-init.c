/* kread2-1226 (doc/core/SPEC.md §15.45): a local of a structure whose flexible array begins inside its size, initialized by an object, in a unit without
   -ftrivial-auto-var-init=zero and -fzero-init-padding-bits=all (object-tail-data.c has both). gcc copies the array's first bytes too; Rust took them for
   padding. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks */
/* c2r-mutant: tail-data-options */
struct two { long a; int n; unsigned char data[]; };
struct three { long a, b; int n; unsigned char data[]; };
struct outer { int x; struct two in; };
#define EACH(T, z) \
void z##_swap(T *d, T *s) { T t = *d; *d = *s; *s = t; } \
void z##_part(T *d, T *s, int i) { T t = s[i]; s[i].n = 0; *d = t; } \
int z##_read(T *s) { T t = *s; return t.data[0] * 256 + t.data[3]; }
EACH(struct two, two)
EACH(struct three, three)
void in_outer(struct outer *d, struct outer *s) { struct outer t = *s; *s = *d; *d = t; }
void a_member(struct two *d, struct outer *s) { struct two t = s->in; s->in = *d; *d = t; }
