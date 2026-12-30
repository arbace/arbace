/* object-asm-system.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned device_read(const volatile void *);
void device_write(unsigned char, volatile void *);
unsigned long stamp(void);
unsigned data_segment(void);
unsigned long flags(void);
void *copy(void *, const void *, unsigned long);
void clear(unsigned char *, long);
int main(void)
{
	unsigned word = 0x01020304;
	char from[] = "the bytes of a string", to[32] = { 0 };
	unsigned long t = stamp();
	device_write(9, &word);
	printf("device: %x\n", device_read(&word));
	printf("stamp: %d\n", stamp() >= t);
	printf("segment: %x\n", data_segment());
	printf("flags: %lx\n", flags() & 0x202);
	printf("copy: %s\n", (char *)copy(to, from, sizeof from));
	clear((unsigned char *)to + 9, 5);
	printf("clear: %s %s\n", to, to + 14);
	return 0;
}
