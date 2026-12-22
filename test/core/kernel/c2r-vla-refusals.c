/* What c2r still refuses of variable length arrays in the hosted profile (queue 818, 818-D4), each function classed c2r-vla by
   its construct: a VLA member of a structure (GNU's: its members' offsets computed where the definition stands), a parameter
   of a pointer to a VLA (its stride a length cstruct keeps only in the declaration's tag), a typedef's VLA (its length
   evaluated at the typedef, not raised), a static VLA (the program's error: C gives a VLA automatic storage only), and a VLA
   a GNU nested function names (its storage the function's c2r_rt block, no static's: 921017-1). Each function's reason is
   pinned (c2r-sample reads these lines, 818's review M2):
   c2r-expect: member c2r-vla a variable length array as a type (a structure's member
   c2r-expect: stride c2r-vla a variable length array as a type (a structure's member
   c2r-expect: typedefd c2r-vla a variable length array whose length cstruct did not raise (a typedef's)
   c2r-expect: fixed c2r-vla a static variable length array: the program's error
   c2r-expect: nested c2r-vla a variable length array a nested function names
   c2r-expect: get c2r-vla a variable length array a nested function names */
#include <stdio.h>

static int member(int n) {
  struct S { int a[n]; int z; } s;
  s.z = 3;
  return (int)sizeof s + s.z;
}
static int stride(int n, char a[2][n]) { a[1][0] = 9; return (int)sizeof a[0]; }
static int typedefd(int n) {
  typedef int T[n];
  T a;
  for (int i = 0; i < n; i++) a[i] = i;
  return a[n - 1] + (int)sizeof(T);
}
static int fixed(int n) {
  static int a[n];
  return (int)sizeof a;
}
static int nested(int n) {
  int a[n];
  int get(int i) { return a[i]; }
  a[1] = 5;
  return get(1);
}

int main(void) {
  char x[8] = {0};
  int r = stride(4, (char (*)[4])x);
  printf("%d %d %d %d %d %d\n", member(2), r, x[4], typedefd(3), fixed(3), nested(2));
  return 0;
}
