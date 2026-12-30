/* Our own writing: each address by the section it stands in; none is printed. */
#include <stdio.h>
extern char __start_caller_a[], __stop_caller_a[], __start_caller_b[], __stop_caller_b[];
long first(long), second(long), plain(long);
void note(const char *what, const void *at) {
  const char *p = at;
  printf("%s %s\n", what, !p ? "0" : p > __start_caller_a && p < __stop_caller_a ? "a" : p > __start_caller_b && p < __stop_caller_b ? "b" : "elsewhere");
}
int main(void) { long r = first(4); r += second(5); printf("%ld\n", r); return 0; }
