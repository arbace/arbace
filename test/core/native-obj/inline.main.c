/* Our own writing: the definitions the program has of both. */
#include <stdio.h>
int step(int k) { return k + 1; }
int stride(int k) { return k + 2; }
extern int (*const table[])(int); int (*step_at(int))(int); int walk(int);
int main(void) {
  printf("%d %d %d\n", table[0] == step, table[1] == stride, table[2] == step_at(2));
  printf("%d %d %d\n", step_at(0) == step, step_at(1) == stride, step_at(2)(1)); printf("%d\n", walk(10)); return 0;
}
