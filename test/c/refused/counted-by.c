/* GNU's counted_by and gcc 15's __builtin_counted_by_ref: what gcc 15.2 refuses (c-attribs.cc's handle_counted_by_attribute, c-decl.cc's
   verify_counted_by_attribute, c-parser.cc's RID_BUILTIN_COUNTED_BY_REF; its gcc.dg/flex-array-counted-by*.c and
   builtin-counted-by-ref.c ask the same). Arbace's own, EPL-1.0. */
/* { dg-do compile } */
/* { dg-options "-std=gnu11" } */
struct no_array { int n; int f __attribute__((counted_by (n))); }; /* { dg-error "attribute is not allowed for a non-array field" } */
struct a_pointer { int n; int *f __attribute__((counted_by (n))); }; /* { dg-error "attribute is not allowed for a non-array field" } */
struct sized { int n; int v[4] __attribute__((counted_by (n))); }; /* { dg-error "attribute is not allowed for a non-flexible array member field" } */
struct zero { int n; int v[0] __attribute__((counted_by (n))); }; /* { dg-error "attribute is not allowed for a non-flexible array member field" } */
struct text { int n; int v[] __attribute__((counted_by ("n"))); }; /* { dg-error "argument is not an identifier" } */
struct nobody { int n; int v[] __attribute__((counted_by (m))); }; /* { dg-error "is not a field declaration in the same structure as" } */
struct outside { int n; struct { int k; int v[] __attribute__((counted_by (n))); } in; }; /* { dg-error "is not a field declaration in the same structure as" } */
struct real { float n; int v[] __attribute__((counted_by (n))); }; /* { dg-error "is not a field declaration with an integer type" } */
struct two { int n, m; int v[] __attribute__((counted_by (n))) __attribute__((counted_by (m))); }; /* { dg-error "conflicts with previous declaration" } */
struct twice { int n, m; int v[] __attribute__((counted_by (n))) __attribute__((counted_by (n))); };
struct truth { _Bool n; int v[] __attribute__((counted_by (n))); };
struct good { int n; int other; int v[] __attribute__((counted_by (n))); } *g;
struct plain { int n; int v[]; } *p;
int *f(void);
void uses(void) {
  *__builtin_counted_by_ref (g->v) = 1;
  __builtin_counted_by_ref (); /* { dg-error "wrong number of arguments to" } */
  __builtin_counted_by_ref (g->v, 10); /* { dg-error "wrong number of arguments to" } */
  __builtin_counted_by_ref (g->other); /* { dg-error "must be an array" } */
  __builtin_counted_by_ref (f ()); /* { dg-error "must be an array" } */
  __builtin_counted_by_ref (&g->v); /* { dg-error "must be an array" } */
  int i = *__builtin_counted_by_ref (p->v); /* { dg-error "void value not ignored" } */
}
