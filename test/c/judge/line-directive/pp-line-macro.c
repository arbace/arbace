/* c406, a finding out of scope (ci's preprocessor): `#line L` with L a macro is replaced first (6.10.4p5), so __LINE__ below
   is 900 for gcc; ci's preprocessor reads only a digit sequence or __LINE__ there */
#define L 900
#line L
_Static_assert (__LINE__ == 900, "__LINE__ after a macro's #line");
int main (void) { return 0; }
