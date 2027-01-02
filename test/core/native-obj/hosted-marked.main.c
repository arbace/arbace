/* Our own writing: how many of the program's constructors begin with endbr64, and whether the place longjmp came back to does. */
#include <stdio.h>
#include <string.h>
extern long there[25]; int asked(void); long again(long, long), weighed(const int *, int);
extern void (*const __init_array_start[])(void) __attribute__((visibility("hidden"))), (*const __init_array_end[])(void) __attribute__((visibility("hidden")));
#ifdef __aarch64__
/* (a word of four bytes: bti c or paciasp where a call comes to, bti j where a jump does; the way back is setjmp's twelfth word) */
#define BACK 11
static int marked(const void *at) { unsigned w; memcpy(&w, at, 4); return w == 0xd503245f || w == 0xd503233f || w == 0xd503249f; }
#else
#define BACK 7
static int marked(const void *at) { return !memcmp(at, "\xf3\x0f\x1e\xfa", 4); }
#endif
int main(void) {
  int n = 0; for (void (*const *f)(void) = __init_array_start; f < __init_array_end; f++) n += marked((const void *) *f);
  printf("%d marked, in the order %d\n", n, asked());
  long r = again(3, 4); printf("%ld, back to a mark: %d\n", r, marked((const void *) there[BACK]));
  int w[6] = {3, -1, 4, 1, -5, 9}; printf("%ld %ld\n", weighed(w, 6), weighed(w, 0));
  return 0;
}
