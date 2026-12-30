/* What c2r still refuses of variable length arrays in the hosted profile (queue 818, 818-D4), each function classed c2r-vla by
   its construct: a VLA member of a structure (GNU's: its members' offsets computed where the definition stands), a pointer
   to a VLA stepped where no declaration holds its sizes (a cast's; a parameter's and an object's are printed since
   c2r-vla-params-1225, c2r-vla-rows.c), a typedef's VLA (its length
   vla-typedef), a tag's of variable size, and a VLA a GNU nested function names (its storage the function's c2r_rt block, no
   static's: 921017-1). Item 480: its static VLA (`static int a[n];`, c2r's "a static variable length array: the program's
   error") is gone: C's checker now refuses the whole program there, "storage size of 'a' isn't constant", as gcc 15.2 does
   (C17 6.7.6.2p2, a constraint: an object of static storage duration has no variably modified type), so no unit holding one
   reaches c2r. Each function's reason is pinned (c2r-sample reads these lines, 818's review M2):
   c2r-expect: member c2r-vla a variable length array as a type (a structure's member
   c2r-expect: stride c2r-vla a step or the size of a pointer to a variable length array whose sizes are not at hand
   c2r-expect: typedefd c2r-vla a type of variable size defined in a block
   c2r-expect: unused c2r-vla a type of variable size defined in a block
   c2r-expect: tagged c2r-vla a type of variable size defined in a block
   c2r-expect: nested c2r-vla a variable length array a nested function names
   c2r-expect: get c2r-vla a variable length array a nested function names */
#include <stdio.h>

static int member(int n) {
  struct S { int a[n]; int z; } s;
  s.z = 3;
  return (int)sizeof s + s.z;
}
static int stride(int n, char *a) { return ((char (*)[n])a)[1][0]; }
static int typedefd(int n) {
  typedef int T[n];
  T a;
  for (int i = 0; i < n; i++) a[i] = i;
  return a[n - 1] + (int)sizeof(T);
}
static int unused(int n) { typedef int T[n++]; return n; }
static int tagged(int n) { struct S { int a[n++]; }; return n; }
static int nested(int n) {
  int marks[n];
  int get(int from) { int sum = 0; for (int i = from; i < n; i += 2) sum += marks[i]; return sum; }
  for (int i = 0; i < n; i++) marks[i] = i * i + 4;
  return get(0) * 100 + get(1);
}
int main(void) {
  char x[8] = {0};
  int r = stride(4, x);
  printf("%d %d %d %d %d %d %d\n", member(2), r, x[4], typedefd(3), nested(2), unused(3), tagged(3));
  return 0;
}
