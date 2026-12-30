#include <stdio.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct cell { long pad; int n; u8 tag; };
u32 add_reg(u32, u32), imm_add(u32), imm_add_far(u32), imm_add_up(u32), imm_sub(u32), imm_and(u32), imm_and_far(u32), zero_number(u32);
u64 add_long(u64, u64), clear_top(u64), imm_or(u64), imm_move(void), imm_named(void);
void store_zero(u32 *, u64 *), store_twice(void *, u32), through(struct cell *, u8), *step(void *), hints(void);
long load_member(struct cell *); int load_at(int *, long), count_up(int), raise_to(int *, int), less(int, int), flags(long, long), tied_narrow(u8), by_symbol(void), by_name(void), listed(void);
int five(int), nine_times(int), hidden(int), is_zero(long), which(int), by_way(int), take(int *, int), checked(int), by_text(int), braces(int), with_fp(int);
u16 mark_half(u16 *); long tied(long, long); _Bool same(long, long); u8 step_down(u8, long *);
u64 in_named(u64); int asks(int, long), stack_read(void); long spoils(long); void store_half(u16 *, u16);
extern char _end[];
int main(void) {
  printf("reg %u %lx %lx\n", add_reg(0xffffffffu, 7), add_long(1ul << 40, 9), clear_top(0x123456789abcul));
  printf("imm %u %x %x %u %x %x\n", imm_add(37), imm_add_far(1), imm_add_up(2), imm_sub(50), imm_and(0x1234567f), imm_and_far(0xfffff));
  printf("imm %lx %lx %lx\n", imm_or(0x11ul), imm_move(), imm_named());
  u32 w[4] = { 1, 2, 3, 4 }; u64 q[3] = { ~0ul, ~0ul, ~0ul };
  store_zero(&w[1], &q[1]); store_twice(&w[2], 77);
  printf("mem %u %u %u %u %lx %lx %lx %u\n", w[0], w[1], w[2], w[3], q[0], q[1], q[2], zero_number(8));
  struct cell c = { 1, -55, 6 }; int a[3] = { 10, 20, 30 };
  printf("mem %ld %d %d %d", load_member(&c), load_at(a, 2), count_up(2), count_up(-1));
  int e = raise_to(&a[1], 5); printf(" %d %d", e, a[1]); e = raise_to(&a[1], 31); printf(" %d %d %d %d\n", e, a[1], less(9, 4), less(9, -4000));
  u16 h[2] = { 0xbeee, 4 }; e = mark_half(h); printf("half %x %x %x\n", e, h[0], h[1]);
  through(&c, 255);
  printf("tie %ld %d %d %d %d %d %ld\n", tied(9, 4), tied_narrow(255), same(3, 3), same(3, 1l << 32 | 3), c.n, c.tag, (long)((char *)step(a) - (char *)a));
  printf("sym %d %d %d\n", by_symbol(), by_name(), listed());
  printf("const %d %d %d\n", five(7), nine_times(7), hidden(300));
  printf("text %d %d\n", by_text(3), by_text(4));
  hints();
  store_half(&h[1], 0x1234); printf("named %lx %d %lx %d %x %x\n", in_named(0x4000000000000011ul), asks(7, 40), spoils(123456789), stack_read(), h[0], h[1]);
  printf("goto %d %d %d %d %d %d %d\n", is_zero(0), is_zero(1l << 40), which(1), which(2), which(4), by_way(8), by_way(6));
  long l[3] = { 1, 2, 0 }; u8 d0 = step_down(1, &l[0]), d1 = step_down(1, &l[1]), d2 = step_down(1, &l[2]);
  printf("goto %d %d %d %d %d %ld %ld %ld\n", take(&a[0], 5), take(&a[0], 11), d0, d1, d2, l[0], l[1], l[2]);
  /* the stop's numbers stand in the program behind their word, wherever the linker put them */
  extern char __data_start[]; int ends = 0; const char word[] = { 'e', 'n' };
  for (char *p = __data_start; p + 8 <= _end; p++) if (p[0] == word[0] && p[1] == word[1] && p[2] == 'd' && p[3] == ':') { u16 n[2]; memcpy(n, p + 4, 4); ends += n[0] == 0x91 && n[1] == 12; }
  printf("stop %d %d\n", checked(4), ends);
  printf("last %x %x %d %d\n", flags(1, 2), flags(5, 5), braces(1), with_fp(39));
}
