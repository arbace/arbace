/* c-options-1224 (a1385's reading): a unit without main calling abs, expanded as gcc's builtin unless the builtins are off
   (cgo's plain-only tier reads :no-builtin as its programs' tier does) */
#include <stdlib.h>
int f(int x) { return abs(x); }
