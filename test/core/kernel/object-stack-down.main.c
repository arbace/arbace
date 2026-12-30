/* object-stack-down.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <setjmp.h>
typedef unsigned long size;
struct bill { long a, b, c; };
void lowered(size); int perhaps(int, int); long early(int); int two_ways(int, int); size arrays(int); int stalls(int, int); struct bill billed(int, long); int curtain(int); int nested(int, int); void deposit(int); int boxes(int, int); void gone(int) __attribute__((noreturn)); void *whence(int); int counted(int), guarded(int); long cask(int, long, const char *); void sealed(int) __attribute__((noreturn));
extern char __start_cellar[], __stop_cellar[], __start_hall[], __stop_hall[];
static size stage, last; static int next; static char *from; static jmp_buf street;
__attribute__((noinline)) void scene(int who) { char here; from = __builtin_return_address(0); last = stage - (size)&here; if (who > 1) printf("scene %d\n", who); }
int draw(void) { return next; }
int tied(const char *rope, int at) { return rope[at]; }
void lights(const char *what, int n) { printf("lights %.5s %d\n", what, n); }
void leave(int n) { printf("leave %d\n", n); longjmp(street, 1); }
int pack(char *a, int n, char *b) { a[0] = n; b[0] = n + 1; return (int)((size)a & 15) + (a != b); }
__attribute__((noinline, section("hall"))) int asked(int n) { char *at = whence(n); return at > __start_hall && at < __stop_hall; }
/* how much deeper than with no length at all; the registers a callee keeps are asked across the call */
static size deeper(size feet) {
  register long b __asm__("rbx") = 11, c __asm__("r12") = 12, d __asm__("r15") = 15;
  char here; stage = (size)&here;
  __asm__ __volatile__("" : "+r"(b), "+r"(c), "+r"(d));
  lowered(feet);
  __asm__ __volatile__("" : "+r"(b), "+r"(c), "+r"(d));
  if (b != 11 || c != 12 || d != 15) printf("a register lost\n");
  return last;
}
int main(void) {
  size none = deeper(0), all = 0; int depths = 0;
  for (size f = 1; f <= 1024; f++) { size d = deeper(f) - none; if (d != all) depths++; all = d; if (d + 16 <= f || d >= f + 16 || d % 16) printf("depth of %lu: %lu\n", f, d); }
  printf("depths %d\n", depths);
  for (next = 1; next < 600; next += 250) printf("perhaps %d %d %d\n", perhaps(20, 1), perhaps(21, 0), perhaps(91, 1));
  { char here; stage = (size)&here; next = 0; perhaps(8, 1); none = last; next = 256; perhaps(8, 1); printf("as deep as drawn: %d\n", last - none > 240 && last - none <= 256 + 16); perhaps(8, 0); printf("not lowered: %d\n", last <= none); }
  printf("early %ld %ld %ld\n", early(-3), early(0), early(30));
  printf("ways %d %d\n", two_ways(7, 0), two_ways(7, 1));
  printf("arrays %lu %lu\n", arrays(3), arrays(40)); printf("stalls %d\n", stalls(4, 9));
  { struct bill b = billed(33, 1000); printf("bill %ld %ld %ld\n", b.a, b.b, b.c); }
  printf("curtain %d %d %d\n", curtain(60), curtain(2), curtain(9));
  printf("nested %d %d %d %d\n", nested(0, 0), nested(0, 5), nested(4, 0), nested(4, 5));
  deposit(20); printf("in the cellar %d\n", from >= __start_cellar && from < __stop_cellar);
  printf("boxes %d %d\n", boxes(5, 90), boxes(200, 3)); printf("asked from the hall %d\n", asked(77));
  printf("counted %d\n", counted(7)); printf("guarded %d\n", guarded(8));
  printf("cask %ld", cask(4, 70, "ale")); printf(" from the cellar %d\n", from >= __start_cellar && from < __stop_cellar); printf("cask %ld\n", cask(9, 80, "mead"));
  if (!setjmp(street)) gone(6);
  if (!setjmp(street)) sealed(9);
  printf("sealed in the cellar %d\n", from >= __start_cellar && from < __stop_cellar);
  return 0;
}
