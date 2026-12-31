/* To be refused: a function of variable arguments that has a guard on the stack, for aarch64 with `-fstack-protector-strong` alone, where the guard is the global __stack_chk_guard. gcc 15.2 compiles it.
   A hotel porter counts the keys on the board. Compiled without -ffreestanding: with it Alpine's gcc turns the guard off by itself. Arbace's own, EPL-1.0. */
/* c2r-flags: -fstack-protector-strong */
/* c2r-gcc-hosted */
/* c2r-refuses: key_board the guard word in the entry of key_board, a variadic function: -mstack-protector-guard=global, one word for all */
typedef __builtin_va_list list;
extern unsigned long way;
extern long count_the_keys(int hooks, list *l);
long key_board(int hooks, ...)
{
	list l;
	long keys;
	way = (unsigned long)__builtin_return_address(0);
	__builtin_va_start(l, hooks);
	keys = count_the_keys(hooks, &l);
	__builtin_va_end(l);
	return keys;
}
