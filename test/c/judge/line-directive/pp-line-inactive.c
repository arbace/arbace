/* c406, a finding out of scope (ci's preprocessor): a #line of an inactive group numbers nothing (6.10.1p6: its directives are
   skipped), so __LINE__ below is 6 for gcc; ci's preprocessor applies every #line when it parses the file (cc's groupPart) */
#if 0
#line 700
#endif
_Static_assert (__LINE__ == 6, "__LINE__ after an inactive #line");
int main (void) { return 0; }
