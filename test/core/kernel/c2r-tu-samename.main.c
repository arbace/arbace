/* The harness of c2r-tu-samename.c (queue 828's fix round): its own internal objects of the TU's names. Expected:
   `1 2`, then `main-name tu-name 20 1 2`. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int q = 2;
int *h_pb = &q;
static int cnt = 20;
static const char *nm = "main-name";
extern int *tu_pa;
const char *tu_name(void);
int tu_cnt(void);
int main(void) {
  printf("%d %d\n", *tu_pa, *h_pb);
  int a = tu_cnt();
  int b = tu_cnt();
  printf("%s %s %d %d %d\n", nm, tu_name(), cnt, a, b);
  return 0;
}
