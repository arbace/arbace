/* { dg-do compile } */
/* gcc 15.2: do_case folds the label with c_fully_fold under -ftrapping-math (gcc/c/c-typeck.cc:13043), no constant for
   1e10 (gcc/fold-const.cc:2274-2276), and check_case_value refuses it (gcc/c-family/c-common.cc:2319-2330). Queue 814,
   review 814's H1; doc/c/SPEC.md §13.1. Expected: refused (gcc's -fsyntax-only owed to the oracle tier). */
int main(void) {
  volatile double one = 1.0;
  switch ((int)(1e10 * one)) {
  case (int)1e10: /* { dg-error "case label does not reduce to an integer constant" } */
    return 1;
  default:
    return 0;
  }
}
