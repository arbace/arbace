/* { dg-do compile } */
/* gcc 15.2: build_enumerator folds the value with c_fully_fold under -ftrapping-math (gcc/c/c-decl.cc:10373-10386), and
   fold_convert_const_int_from_real gives no constant for 1e10 (gcc/fold-const.cc:2274-2276): not an integer constant.
   Queue 814, review 814's H1; doc/c/SPEC.md §13.1. Expected: refused (gcc's -fsyntax-only owed to the oracle tier). */
enum { E1 = (int)1e10 }; /* { dg-error "enumerator value for 'E1' is not an integer constant" } */
int main(void) { return E1 != 0; }
