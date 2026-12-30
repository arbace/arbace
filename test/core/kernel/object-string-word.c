/* K3 (doc/core/SPEC.md §15.3): a string literal converted to an integer, as a system call's argument is, and one as a condition. Judged by
   core-kernel c2r-objects-judge against gcc's object of this file, linked with object-string-word.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: str-int */
extern long call(long, long, long);
long empty(int fd) { return call(fd, (long)"", (long)"path"); }
int second(void) { unsigned long at = (unsigned long)"abc"; return *(const char *)(at + 1); }
int chosen(int k) { return *(const char *)(k ? (long)"yes" : (long)"no"); }
int wide(void) { return ((const __WCHAR_TYPE__ *)(unsigned long)L"wide")[2]; }
_Bool truth(void) { return "x"; }
int both(int k) { int n = 0; if (k && "text") n = 1; if ("") n += 2; if (!"no") n += 4; return n + ("c" ? 8 : 16); }
