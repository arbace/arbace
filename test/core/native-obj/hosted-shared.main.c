#include <stdio.h>
#include <pthread.h>
/* the program's own of the library's names */
int common = 500, programs = 6; int asked(void) { return 11; } int of_program(int k) { return k * 2; }
__thread int theirs = 12;
extern int mine, fixed, began, *place(int), *thread_place(int), *counter(void), all(void), sum(void), by_table(int), (*which(int))(void), (*taken(void))(int);
extern __thread int each;
extern long around(long, long, long, long, long, long, double);
int log_of(int n) { printf("the end %d\n", n); fflush(stdout); return 0; }
static void *run(void *arg) {
  long k = (long) arg; static char out[4][400]; int n = 0;
  for (int i = 0; i < 3; i++) n += snprintf(out[k] + n, 400 - n, " %ld", around(k, i + 2, 3, 4 + k, 5, 6 + i, 1.25 * k));
  for (int i = 0; i < 6; i++) n += snprintf(out[k] + n, 400 - n, " %d", *thread_place(i));
  n += snprintf(out[k] + n, 400 - n, " %d %d %d %s", *counter(), *counter(), each, &each == thread_place(0) && &theirs == thread_place(3) ? "one" : "two");
  return out[k];
}
int main(void) {
  pthread_t t; void *r;
  printf("%d %d %d\n", began, all(), sum());
  for (int i = 0; i < 4; i++) printf("%d %d ", which(i)(), by_table(i));
  for (int i = 0; i < 6; i++) printf("%d ", *place(i));
  printf("\n%d %d %d %d %d\n", place(6) == 0, which(0) == asked, taken() == of_program, place(0) == &common, place(1) == &mine);
  for (long k = 0; k < 4; k++) { pthread_create(&t, 0, run, (void *) k); pthread_join(t, &r); puts(r); }
  puts(run(0)); fflush(stdout);
  return 0;
}
