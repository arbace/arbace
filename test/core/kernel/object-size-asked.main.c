/* object-size-asked.c's harness: which way `slow_train` goes is not printed, for the two compilers differ there. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
static int night;
int back(short *, int), siding(const short *);
short *new_track(const short *, unsigned long);
void at_night(const short *, short *), whistle(short *, const short *);
static void show(const char *what, const short *t) { printf("%s:", what); for (; *t; t++) printf(" %d", *t); printf("\n"); }
int head_first(const short *train, short *track) { int k = 0; do track[k] = train[k]; while (train[k++]); printf("head first, %d\n", k); return k; }
int slowly(const short *train, short *track) { int k = 0; do track[k] = train[k]; while (train[k++]); if (!night) printf("slowly, %d\n", k); return k; }
int turned(const short *train, short *track, unsigned long places) {
  if (places > 1000) { if (!night) printf("no such track\n"); for (places = 0; (track[places] = train[places]); places++) ; return 0; }
  for (unsigned long k = 0; k < places; k++) track[places - 1 - k] = train[k];
  return printf("turned, %lu places\n", places);
}
void signal(const short *track) { show("in the siding", track); }
short *lay(int gauge, unsigned long bytes) { printf("%d mm, %lu bytes\n", gauge, bytes); return calloc(1, bytes); }
int main(void) {
  short yard[24], far[8] = { 0 };
  for (int k = 0; k < 23; k++) yard[k] = 100 + 3 * k;
  yard[23] = 0;
  printf("%d\n", back(yard, 5)); show("the yard", yard);
  printf("%d\n", siding((const short[]){ 0, 7, 8, 9, 10 }));
  printf("%d\n", siding((const short[]){ 0, 0, 9, 10 , 11, 12 }));
  for (unsigned long bytes = 6; bytes < 11; bytes += 2) free(new_track((const short[]){ 21, 22, 23, 24, 25, 0 }, bytes));
  night = 1; at_night(yard + 14, far); show("far", far);
  night = 0; whistle(far, yard + 16); show("far", far);
  return 0;
}
