/* A statement expression outside every function: what gcc 15.2 refuses (c-parser.cc, building_stmt_list_p; gcc.dg/pr84721.c, 20041014-1.c), a
   parameter list's bound with it, and the bound of a function nested in another, which it takes (gcc.dg/noncompile/pr30552-4.c).
   Its mutant: CI_WORDS_MUTANT=statement-expr. Arbace's own, EPL-1.0. */
/* { dg-do compile } */
/* { dg-options "-std=gnu11 -w" } */
int cells[({ 3; })]; /* { dg-error "braced-group within expression allowed only inside a function" } */
extern int asked (int n, int a[({ 3; })]); /* { dg-error "braced-group within expression allowed only inside a function" } */
int defined (int n, int a[({ extern int far_off (int) __asm__ ("far_other"); 3; })]) { return a[n]; } /* { dg-error "braced-group within expression allowed only inside a function" } */
int inside (int n) {
  extern int block (int a[({ 3; })]);
  int nested (int a[({ int b = 3; b; })]) { return a[0] + ({ n; }); }
  int own[({ 3; })];
  own[0] = ({ int t = n; t + 1; });
  return nested (own) + sizeof (({ own[0]; }));
}
