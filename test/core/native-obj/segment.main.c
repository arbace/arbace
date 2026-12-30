/* Our own writing. */
#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
typedef unsigned long ul; typedef unsigned char u8;
struct cpu { ul pad; int count; short small; u8 flag; signed char sign; unsigned wide; ul stamp; _Bool on; int list[4]; struct { u8 a, b; } in; };
int count(int), pick(int), at(ul, int), near(void *); long mix(void); void set(short, u8, signed char, unsigned, _Bool); ul stamp(ul);
static struct cpu cpus[2] = { { .count = 5, .stamp = 1ul << 50, .list = { 1, 2, 3, 4 }, .in = { 6, 7 } }, { .list = { 0, 90 }, .in = { 9 } } };
int main(void) {
  int here = 0; if (syscall(SYS_arch_prctl, 0x1001, cpus)) return 3;
  printf("%d %d\n", count(3), count(-10)); set(-300, 250, -3, 4000000000u, 1); printf("%ld %d\n", mix(), cpus[0].on); printf("%lx %lx\n", stamp(77), cpus[0].stamp);
  printf("%d %d %d\n", pick(2), pick(2), cpus[0].list[2]); printf("%d %d %d\n", at(0, 0), at(0, 1), near(&here));
}
