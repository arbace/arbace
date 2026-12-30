/* object-asm-percpu.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <unistd.h>
struct area {
	int count;
	unsigned flags;
	unsigned long total;
	unsigned long degrees;
	unsigned char small;
};
extern struct area areas[2];
#define SET_GS 0x1001
#define SYS_ARCH_PRCTL 158
void own_add(int n);
void add_at(int *p, int n);
void own_inc(void);
void own_and(unsigned n);
void own_write_byte(unsigned char n);
unsigned long own_read(void);
_Bool other_warmer(void);
int emptied_into(int sum);
_Bool own_swap_if(unsigned long old, unsigned long new);
long degrees_apart(void);

int main(void)
{
	int a, b;
	unsigned long r;
	areas[0].degrees = 19;
	areas[1].degrees = 23;
	if (syscall(SYS_ARCH_PRCTL, SET_GS, sizeof(struct area)) != 0) {
		puts("no %gs");
		return 1;
	}
	own_add(41);
	own_inc();
	printf("add: %d %d\n", areas[0].count, areas[1].count);
	add_at(&areas[0].count, 1000);
	printf("add_at: %d %d\n", areas[0].count, areas[1].count);
	own_and(0x0f);
	printf("and: %x %x\n", areas[0].flags, areas[1].flags);
	own_write_byte(7);
	printf("write: %d %d\n", areas[0].small, areas[1].small);
	r = own_read();
	printf("read: %lu\n", r);
	a = other_warmer();
	printf("warmer: %d, by %ld\n", a, degrees_apart());
	areas[0].degrees = 30;
	a = other_warmer();
	printf("warmer: %d, by %ld\n", a, degrees_apart());
	a = emptied_into(5);
	printf("emptied: %d %d %d\n", a, areas[0].count, areas[1].count);
	a = own_swap_if(2000, 3000);
	b = own_swap_if(2000, 4000);
	printf("cmpxchg: %d %d %lu %lu\n", a, b, areas[0].total, areas[1].total);
	return 0;
}
