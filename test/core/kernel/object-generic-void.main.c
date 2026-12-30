/* object-generic-void.c's harness */
#include <stdio.h>
void put(int v) { printf(" i%d", v); }
void put_long(long v) { printf(" l%ld", v); }
void put_text(const char *s) { printf(" %s", s); }
void statement(int), casted(int), returned(int), loop(int), beside(int), nested(int);
int comma(int), arms(int), inner(int);
int main(void) {
  statement(1); casted(2); printf("\n");
  printf(" = %d", comma(5)); printf(" = %d", arms(3)); printf(" = %d\n", arms(0));
  returned(7); loop(3); beside(8); printf("\n");
  nested(4); printf(" = %d\n", inner(6));
  return 0;
}
