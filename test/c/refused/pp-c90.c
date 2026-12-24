/* { dg-do preprocess } */
/* { dg-options "-std=c90 -w" } */
/* c-pp-dg-1224: strict C90 has no // comment: two / before a * or on a directive's line, else an error, the first of a file alone. */
int a = 8 //* a comment */ 2
;
#if 4 //* four by */ 2
int two;
#else
#error "a comment in a directive"
#endif
#if 0
// skipped
#endif
int b; // the first /* { dg-error "C.. style comments are not allowed in ISO C90" } */
int c; // the second
