/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-names-1224: names of gcc's that are keywords, where a program declares one (gcc/c-family/c-common.cc's c_common_reswords); a builtin that is
   a function's name alone is a program's to declare. */
int __builtin_convertvector = 1; /* { dg-error "expected identifier or '\\(' before '__builtin_convertvector'" } */
int __builtin_has_attribute(int a); /* { dg-error "expected identifier or '\\(' before '__builtin_has_attribute'" } */
typedef int __builtin_va_arg; /* { dg-error "expected identifier or '\\(' before '__builtin_va_arg'" } */
struct S { int __builtin_shufflevector; }; /* { dg-error "expected identifier or '\\(' before '__builtin_shufflevector'" } */
enum { __builtin_tgmath }; /* { dg-error "expected identifier before '__builtin_tgmath'" } */
int f(int __builtin_complex); /* { dg-error "expected ';', ',' or '\\)' before '__builtin_complex'" } */
int g(void) {
  int __builtin_stdc_bit_ceil = 2; /* { dg-error "expected identifier or '\\(' before '__builtin_stdc_bit_ceil'" } */
  return 0;
}
int h(int __builtin_choose_expr) { return 0; } /* { dg-error "expected ';', ',' or '\\)' before '__builtin_choose_expr'" } */
int __builtin_popcount = 1, convertvector = 2;
struct T { int __builtin_memcpy, __builtin_expect; } t;
