/* { dg-do compile } */
/* gcc 15.2: a constexpr object's initializer is judged an integer constant expression before it is folded
   (gcc/c/c-typeck.cc:8891-8893, int_const_expr on the unfolded initializer: a FIX_TRUNC_EXPR is no INTEGER_CST), and
   check_constexpr_init refuses it (c-typeck.cc:9156, 9172-9173, from 9649); C23 6.6p4 makes it a constraint violation. The
   saturated value of a static initializer's fold is never reached. Queue 814, its second review's M1; doc/c/SPEC.md §13.1.
   Expected: refused (gcc's -fsyntax-only owed to the oracle tier). */
constexpr int k = (int)1e10; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
constexpr unsigned u = (unsigned)-1.0; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
int main(void) {
  constexpr int k2 = (int)-1e10; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr unsigned u2 = (unsigned)-1.0; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  return k + u + k2 + u2 != 0;
}
