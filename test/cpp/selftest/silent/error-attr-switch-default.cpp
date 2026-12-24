// error-attr's fourth control (a32a3ed's second look at 4ed9bd0550): a switch whose condition is a constant, a case or the default
// taking it, and a call of a function with GNU's error attribute under the labels no execution reaches -- a case that does not match,
// the default when a case matches, after a break -- while the statements falling in from the label taken are reached. g++ 15.2 and
// clang++ 23 write only what is reached and take each (clang's EmitSwitchStmt); refused at 4ed9bd0550, which took a constant switch
// only when no case and no default took it.
#include <stdio.h>
extern "C" int er(int) __attribute__((error("er must not be called")));
extern "C" int er(int) { return 1; }
int main() {
  int x = 0, y = 0, z = 0;
  switch (0) { case 1: er(1); break; default: x = 2; }
  switch (1) { case 0: er(2); case 1: y += 10; case 2: y += 100; break; case 3: er(3); default: er(4); }
  switch (5) { case 1: er(5); break; default: z += 1; case 2: z += 20; break; case 3: er(6); }
  printf("%d %d %d\n", x, y, z);
  return 0;
}
