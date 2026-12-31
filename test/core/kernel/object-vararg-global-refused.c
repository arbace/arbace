/* To be refused: a function of variable arguments that has a guard on the stack, for x86-64 with `-fstack-protector-strong -mstack-protector-guard=global`, where the guard is the global __stack_chk_guard. Written without gcc for x86-64 and without rustc; clang 23.1.5 compiles it.
   A fishmonger weighs a catch. Compiled without -ffreestanding: with it Alpine's gcc turns the guard off by itself. Arbace's own, EPL-1.0. */
/* c2r-flags: -fstack-protector-strong -mstack-protector-guard=global */
/* c2r-gcc-hosted */
/* c2r-refused: scales: the guard word in the entry of scales, a variadic function: -mstack-protector-guard=global, one word for all */
typedef __builtin_va_list catch;
extern unsigned long left_by;
extern long weigh(int fish, catch *c);
long scales(int fish, ...)
{
	catch c;
	long pounds;
	__builtin_va_start(c, fish);
	pounds = weigh(fish, &c);
	__builtin_va_end(c);
	left_by = (unsigned long)__builtin_return_address(0);
	return pounds;
}
