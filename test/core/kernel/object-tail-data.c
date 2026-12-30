/* kflex-1226 (doc/core/SPEC.md §15.45): a structure whose flexible array begins inside its size, assigned from what is no object: a conditional, an
   assignment, a statement expression, a local whose address nothing takes. gcc copies the structure's bytes, the array's first ones too; c2r took them for
   padding and wrote zero there. Of two scalars, of three, with the array in a union, in a member, in a union's member. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: tail-data */
struct two { long a; int n; unsigned char data[]; };
struct three { long a, b; int n; unsigned char data[]; };
struct held { int a; union { short h; struct { struct { } none; unsigned char v[]; }; } u; int al[0]; };
struct outer { int x; struct two in; };
union either { struct two x; int w[3]; };
extern int steps;
static __attribute__((noinline)) int step(int v) { steps = steps * 7 + v; return v; }
#define EACH(T, z) \
void z##_plain(T *d, T *s) { *d = *s; } \
void z##_chosen(T *d, T *s, T *o, int c) { *d = c ? *s : *o; } \
void z##_block(T *d, T *s) { *d = ({ T *p = s; *p; }); } \
void z##_twice(T *d, T *s, T *o) { *d = *o = *s; } \
void z##_swap(T *d, T *s) { T t = *d; *d = *s; *s = t; } \
void z##_local(T *d, T *s) { T t; t = *s; *d = t; } \
void z##_moved(T **d, T *s, int c) { *(*d)++ = c ? s[1] : ({ (*d)++; s[0]; }); } \
void z##_ordered(T *d, T *s, int c) { d[step(1)] = c ? s[step(2)] : ({ T q = *s; step(3); q; }); } \
long z##_used(T *d, T *s, T *o, int c) { return (*d = c ? *s : *o).a; } \
void z##_literal(T *d, T *s, int c) { *d = c ? *s : (T){ .a = 3 }; } \
void z##_nested(T *d, T *s, int c) { *d = c > 1 ? *s : c > 0 ? s[1] : *d; }
EACH(struct two, two) EACH(struct three, three) EACH(struct held, held)
void in_outer(struct outer *d, struct outer *s, struct outer *o, int c) { *d = c ? *s : *o; }
void in_member(struct outer *d, struct outer *s, int c) { d->in = c ? s->in : s[1].in; }
void in_union(union either *d, union either *s, union either *o, int c) { *d = c ? *s : *o; }
