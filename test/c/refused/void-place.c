/* A void place assigned to: what gcc 15.2 refuses (c-typeck.cc's build_modify_expr, whose require_complete_type asks the left operand before
   it asks an lvalue), and what of a dereferenced void * it takes under gnu11 (6.5.3.2: a void expression). Its mutant: CI_WORDS_MUTANT=void-place.
   Arbace's own, EPL-1.0. */
/* { dg-do compile } */
/* { dg-options "-std=gnu11 -w" } */
extern void put (int);
extern int any ();
void left (void *p, const void *cp, int a, int *ip) {
  *p = 1; /* { dg-error "invalid use of void expression" } */
  p[0] = 1; /* { dg-error "invalid use of void expression" } */
  *p += 1; /* { dg-error "invalid use of void expression" } */
  *cp = 1; /* { dg-error "invalid use of void expression" } */
  *(void *) ip = a; /* { dg-error "invalid use of void expression" } */
  *p = *p; /* { dg-error "invalid use of void expression" } */
  put (1) = a; /* { dg-error "invalid use of void expression" } */
}
void beside (void *p, int a) {
  any (*p); /* { dg-error "invalid use of void expression" } */
  a = -*p; /* { dg-error "" } */
  int i = *p; /* { dg-error "void value not ignored" } */
  (*p)++; /* { dg-error "" } */
}
void *taken (void *p, int a) {
  *p;
  (void) *p;
  a ? *p : (void) 0;
  a = sizeof *p + _Alignof (*p);
  a = (*p, 1);
  *(void **) p = p;
  __typeof__ (*p) *q = &*p;
  return q;
}
void given (void *p) { return *p; }
