/* Our own writing. The two functions the options name, each counted; compiled without the options, as are main's own calls. */
#include <stdio.h>
#include <string.h>
typedef long (*pier)(long);
struct cargo { long crates[600]; };
extern const pier piers[2]; pier lend(void);
long leaf(long), land(pier, long), tour(long, long), quay(long), wharf(long), early(pier, long), wide(long), shoal(long), open_call(pier, long), open_return(long), tagged(long); void load(struct cargo *, const struct cargo *);
long back, by;
#define BY(r) ".globl __x86_indirect_thunk_" #r "\n__x86_indirect_thunk_" #r ": incq by(%rip)\njmp *%" #r "\n"
__asm__(".text\n.globl __x86_return_thunk\n__x86_return_thunk: incq back(%rip)\nret\n"
        BY(rax) BY(rbx) BY(rcx) BY(rdx) BY(rsi) BY(rdi) BY(rbp) BY(r8) BY(r9) BY(r10) BY(r11) BY(r12) BY(r13) BY(r14) BY(r15));
static long own(long a) { return a ^ 1; }
#define COUNTED(what) do { back = by = 0; long r = (what); printf(#what " %ld: %ld back, %ld by\n", r, back, by); } while (0)
int main(void) {
  static struct cargo a, b;
  COUNTED(leaf(5)); COUNTED(land(own, 6)); COUNTED(land(leaf, 6)); COUNTED(tour(0, 4)); COUNTED(tour(1, 4)); COUNTED(land(lend(), 1)); COUNTED(land(shoal, 8));
  COUNTED(quay(10)); COUNTED(wharf(11)); COUNTED(early(own, 3)); COUNTED(wide(1)); COUNTED(open_call(own, 2)); COUNTED(open_return(3)); COUNTED(tagged(3));
  for (int i = 0; i < 600; i++) a.crates[i] = i * i - 7;
  load(&b, &a); printf("%d\n", memcmp(&a, &b, sizeof a));
  return 0;
}
