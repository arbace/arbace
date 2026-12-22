/* item 406: only the directives the preprocessor executes number the lines: the #line of an inactive group is none (the
   first error at line 6); an active group's is (801); one between an initializer's elements is too (901) */
#if 0
#line 700
#endif
_Static_assert (0, "after an inactive #line");
#if 1
#line 800 "y.c"
#endif
_Static_assert (0, "after an active #line");
int x[] = { 1,
#line 900
  2 };
_Static_assert (0, "after an initializer's #line");
int main (void) { return 0; }
