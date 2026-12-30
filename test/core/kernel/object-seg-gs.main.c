#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <unistd.h>
typedef unsigned long ul;
struct pt { int x; short y; signed char z; _Bool on; };
struct box { ul id; struct pt at[3]; struct { int in; float f; }; double d; struct box *next; struct box *peer; int (*fn)(int); ul pad[3]; int tail[]; };
extern char __start_seg_area[], __stop_seg_area[];
extern unsigned char c1; extern short c2; extern int c4; extern ul c8; extern struct box own;
__attribute__((section("seg_area"))) int outside = 1000000;
int sum(void); void bump(void); int used(int); int count(int); int **slot(void);
int part(struct box *, int); void part_put(struct box *, int, int); double real(struct box *); ul flat(struct box *); ul peer(struct box *);
int call(struct box *, int); int last(struct box *, long); int walk(int *, int);
ul where(void); ul here(ul); int tested(int); int get_twice(int *); int vget(volatile int *); int vget_twice(volatile int *);
void put(int *, int); int wait_here(void); ul xadd_of(ul); int locked(int *, int);
int lea(struct box *, int, int); float loaded(struct box *);
static int thrice(int v) { return v * 3; }
static char *copy;                                   /* the copy gs is at */
#define IN(o) (*(__typeof__(o) *) (copy + ((char *) &(o) - __start_seg_area)))
static void at(char *base) { if (syscall(SYS_arch_prctl, 0x1001, base)) { puts("arch_prctl"); _exit(1); } }
static void on(int s) { IN(c4) = 77; }
static void run(int k, char *area, ul len) {
  struct box far = { .id = 500 + k }; int a, b; static int kept;
  copy = area + 4096; memcpy(copy, __start_seg_area, len);
  if (copy < __start_seg_area) { puts("the copy lies below the section"); _exit(1); }
  ul base = copy - __start_seg_area;
  IN(outside) = 100 * k; IN(own).id = 40 + k; IN(own).d = k; IN(own).f = 1.25f; IN(own).fn = thrice; IN(own).next = &far; IN(own).peer = &own;
  at((char *) base);
  printf("%d: sum %d", k, sum()); bump();
  printf(" bump %d %d %d %lu %d", IN(c1), IN(c2), IN(c4), IN(c8), sum());
  a = used(30 + k); printf(" used %d %d %d", a, IN(c4), IN(c2));
  *(int **) ((char *) slot() + base) = &kept; printf(" slot %d", *(int **) ((char *) slot() + base) == &kept);
  part_put(&own, 0, 5 + k); a = part(&own, 0); b = count(1);
  printf("\n   part %d %d in %d count %d", a, IN(own).at[0].x, IN(own).in, b);
  printf(" real %g flat %lu peer %lu call %d", real(&own), flat(&own), peer(&own), call(&own, k + 1));
  /* numbers of our own: gs at the area itself */
  at(area);
  int row[4] = { 1, 2, 3, k }; memcpy(area + 64, row, sizeof row);
  printf("\n   walk %d", walk((int *) 64, 4)); printf(" last %d", last((struct box *) (64 - offsetof(struct box, tail)), 3));
  a = get_twice((int *) 64); b = vget((int *) 68); printf(" get %d %d %d", a, b, vget_twice((int *) 72));
  put((int *) 76, 9 + k); printf(" put %d", ((int *) area)[19]);
  at((char *) base);
  printf("\n   where %lu here %lu tested %d%d%d", where(), here(base), tested(0), tested(1), tested(2));
  ul x = xadd_of(10); printf(" xadd %lu %lu", x, IN(c8));
  a = locked(&outside, 5); printf(" locked %d %d %d %d", a, IN(outside), IN(c4), IN(c2));
  a = lea(&own, 1, 7 + k); printf(" lea %d %d %d loaded %g", a, IN(c4), IN(own).at[1].x, loaded(&own));
  IN(c4) = 0; setitimer(ITIMER_REAL, &(struct itimerval) { { 0, 0 }, { 0, 20000 } }, 0);
  printf(" wait %d\n", wait_here());
}
int main(void) {
  ul len = __stop_seg_area - __start_seg_area;
  char *m = mmap(0, 16384, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  signal(SIGALRM, on); setvbuf(stdout, 0, _IONBF, 0);
  run(1, m, len); run(2, m + 8192, len);
  /* the section itself as it was */
  printf("%d %d %d %lu %lu %d\n", c1, c2, c4, c8, own.id, outside);
  return 0;
}
