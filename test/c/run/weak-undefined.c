/* ci-run verdict: exit 0. The address of a function its unit declares weak and nothing defines is 0, under an asm label too: ci
   took it for one, and a call guarded by `if (f)` ended the run (the review of c-left-3-1223). In an expression, a table, a
   structure, a call's argument, a condition; beside one the unit defines and one of the C
   library that the program's start pulls from the archive (another's address is 0 in a static link). gcc 15.2.0, -O0 and -O2: 0. */
extern int no(void) __attribute__((weak));
extern int lab(void) __asm__("lab_symbol") __attribute__((weak));
__attribute__((weak)) int yes(void) { return 3; }
int later(void) __attribute__((weak));
extern void exit(int) __attribute__((weak));
int (*tab[3])(void) = {no, yes, lab};
struct { int k; int (*f)(void); } st = {1, no};
static int (*const cp)(void) = &no;
static int call(int (*f)(void)) { return f ? f() : -1; }
static int block(void) { extern int inner(void) __attribute__((weak)); return inner ? inner() : -2; }
int main(void) {
  int (*p)(void) = no;
  if (no || lab || p || !yes) return 1;
  if (no != 0 || &lab != 0 || (long)no != 0) return 2;
  if (tab[0] || tab[1] != yes || tab[2] || st.f || cp) return 3;
  if (call(no) != -1 || call(yes) != 3 || call(lab) != -1 || call(later) != 2) return 4;
  if (block() != -2 || (no ? no() : 9) != 9) return 5;
  return exit == 0 ? 6 : 0;
}
int later(void) { return 2; }
