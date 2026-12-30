#include <stdio.h>
extern char __start_desk_text[] __attribute__((weak)), __stop_desk_text[] __attribute__((weak));
extern int calls; int twice(int);
int main(void) {
  printf("%d %d\n", twice(4), __start_desk_text != 0); fflush(stdout);
  if (!__start_desk_text) return 3;
  int (*f)(int) = (int (*)(int))__start_desk_text;
  printf("%d", f(5)); printf(" %d\n", calls);
  return 0;
}
