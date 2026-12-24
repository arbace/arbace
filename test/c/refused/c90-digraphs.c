/* { dg-do compile } */
/* { dg-options "-std=c90 -w" } */
/* c-names-1224: strict C90 has no digraphs (C94's, 6.4.6p3; gcc/libcpp/init.cc's lang_defaults at gcc-15.2.0): two tokens each. */
#define S(x) #x
#define T(x) S(x)
#define J(a, b) T(a%:%:b)
char s[sizeof J(x, y) == 7 ? 1 : -1]; /* "x%:%:y", no paste */
%:define X 1 /* { dg-error "expected identifier or '\\(' before '%' token|unexpected '%'" } */
