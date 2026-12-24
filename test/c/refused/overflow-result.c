/* { dg-do compile } */
/* gcc 15.2: check_builtin_function_arguments (gcc/c-family/c-common.cc) takes no _Bool and no enum for the result of
   __builtin_OP_overflow and __builtin_OP_overflow_p; the checker had taken both (c2r-silent-1224). Expected: refused. */
enum e { E0 };
int f(int x, int y, _Bool b, enum e e, _Bool *pb, enum e *pe) {
  int r = __builtin_add_overflow_p(b, e, x); /* any integer an operand */
  r += __builtin_add_overflow_p(x, y, b); /* { dg-error "has boolean type" } */
  r += __builtin_mul_overflow_p(x, y, e); /* { dg-error "has enumerated type" } */
  r += __builtin_sub_overflow(x, y, pb); /* { dg-error "has pointer to boolean type" } */
  r += __builtin_add_overflow(x, y, pe); /* { dg-error "has pointer to enumerated type" } */
  return r;
}
