/* Our own writing: near.c's other side. */
#include <stdio.h>
int kettle[5] = { 100, 200, 300, 400, 500 }; long lid(long a) { return a * 3; }
int *spot(int); long serve(int, long), all(void); const char *said(int); extern int cups; extern const char label[];
int main(void) {
  for (int i = 0; i < 5; i++) printf("%d %s ", *spot(i), said(i));
  *spot(2) = 9; long a = serve(0, 40), b = serve(1, 40); printf("%d %ld %ld %ld %d %s %s\n", *spot(2), a, b, all(), cups, said(7), label); return 0;
}
