/* Statements that reach an object's other copy through a segment (doc/core/SPEC.md §15.32): each names areas[0], and `%gs:` before the operand, whose base the
   harness sets to one area's size, makes it areas[1]. Two rooms and what is counted in each. The operand is a symbol, a symbol and a distance, or what a register holds.
   Judged against gcc's object of this file, linked with object-asm-percpu.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: %gs:({ */
/* c2r-text: %gs:{ */
/* c2r-text: +8(%rip) */
/* c2r-no-text: c2r_asm_ */
/* c2r-mutant: asm-mem */
struct area {
	int count;
	unsigned flags;
	unsigned long total;
	unsigned long degrees;
	unsigned char small;
};
struct area areas[2] = { { 100, 0xff, 1000, 0, 0 }, { 1, 0x3f, 2000, 0, 0 } };

void own_add(int n) { __asm__ __volatile__("addl %[n], %%gs:%[count]" : [count] "+m"(areas[0].count) : [n] "r"(n) : "cc"); }
void add_at(int *p, int n) { __asm__ __volatile__("addl %1, %%gs:%0" : "+m"(*p) : "r"(n) : "cc"); }
void own_inc(void) { __asm__ __volatile__("incl %%gs:%0" : "+m"(areas[0].count) : : "cc"); }
void own_and(unsigned n) { __asm__ __volatile__("andl %[n], %%gs:%[flags]" : [flags] "+m"(areas->flags) : [n] "r"(n) : "cc"); }
void own_write_byte(unsigned char n) { __asm__ __volatile__("movb %b[n], %%gs:%[small]" : [small] "=m"(areas[0].small) : [n] "q"(n)); }

unsigned long own_read(void)
{
	unsigned long total;
	__asm__ __volatile__("movq %%gs:%[from], %[total]" : [total] "=r"(total) : [from] "m"(areas[0].total));
	return total;
}

/* whether the other room is the warmer: its place told as a constant address */
_Bool other_warmer(void)
{
	unsigned long there;
	__asm__ __volatile__("movq %%gs:%a[from], %[there]" : [there] "=r"(there) : [from] "i"(&areas[0].degrees) : "memory");
	return there > areas[0].degrees;
}

/* the other room's count is counted into a sum, and the room is empty after; twice what is there now, less what was */
int emptied_into(int sum)
{
	int all = sum;
	__asm__ __volatile__("addl %%gs:%[count], %[all]; movl $0, %%gs:%[count]" : [count] "+m"(areas[0].count), [all] "+r"(all) : : "cc");
	return all * 2 - sum;
}

_Bool own_swap_if(unsigned long old, unsigned long new)
{
	_Bool done;
	__asm__ __volatile__("cmpxchgq %[new], %%gs:%[total]" : [total] "+m"(areas[0].total), "+a"(old), "=@cce"(done) : [new] "r"(new));
	return done;
}

/* by how many degrees the rooms differ: one read here, one there, the rest is C's */
long degrees_apart(void)
{
	unsigned long there;
	__asm__ __volatile__("movq %%gs:%[degrees], %[there]" : [there] "=r"(there) : [degrees] "m"(areas[0].degrees));
	return there > areas[0].degrees ? there - areas[0].degrees : areas[0].degrees - there;
}
