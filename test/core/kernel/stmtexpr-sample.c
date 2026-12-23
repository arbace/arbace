/* Unused statement expressions the pass `dead` takes apart (doc/core/SPEC.md §34, op-corners-1223): the parts of a wide division
   whose value goes through a temporary, statement expressions with statements of their own (a volatile access, a loop), stand
   in an scf.seq, where no statement may: each stays whole there (the passes refused the unit until then). Control splice-stmts.
   gcc 15.2 -O0 gives 3. */
int main(int c, char **v) {
  int n = 0;
  long double l = ({ volatile long double x = 3.0L; x; }) / ({ volatile long double y = c; y; });
  (void) (({ while (n < c) n++; 2.0L; }) / ({ volatile long double z = 5.0L; z; }));
  return (int) l - (n != c);
}
