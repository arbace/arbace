/* c406, a finding out of scope (ci's preprocessor): GNU's linemarker `# N "FILE"` numbers the lines after it as #line does
   (libcpp's do_linemarker), so __LINE__ below is 1000 for gcc; ci's preprocessor reads no linemarker's number */
# 1000 "x.c"
_Static_assert (__LINE__ == 1000, "__LINE__ after a linemarker");
int main (void) { return 0; }
