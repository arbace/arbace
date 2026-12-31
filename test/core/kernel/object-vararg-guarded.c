/* Functions of variable arguments and the guard on the stack, for x86-64 with `-fstack-protector-strong -mstack-protector-guard-reg=gs -mstack-protector-guard-symbol=__ref_stack_chk_guard`: the guard is the word __ref_stack_chk_guard, reached by way of gs, whose base is 0 in a program on Linux. `strongroom` has no array, but its list's address goes to the harness, and that's enough for a guard, which lies directly behind the list's 24 bytes; in the Rust behind the list of the entry, of which the body hands on a copy. `counter` and `doorstep` do the same and are let off, one by no_stack_protector, the other by optimize("no-stack-protector"); `street` never starts its list, so it has none either. Each notes its way back.
   A bank: coins are counted out of a purse. Judged with object-vararg-guarded.main.c. Clang 23.1.5 doesn't know optimize(...), warns of it and gives `doorstep` a guard. Compiled without -ffreestanding: with it Alpine's gcc turns the guard off by itself. Arbace's own, EPL-1.0. */
/* c2r-flags: -fstack-protector-strong -mstack-protector-guard-reg=gs -mstack-protector-guard-symbol=__ref_stack_chk_guard -fcf-protection=none */
/* c2r-gcc-hosted */
/* c2r-text: "mov r11, qword ptr gs:[rip + __ref_stack_chk_guard]", "mov qword ptr [rsp + 24], r11" */
/* c2r-text: "call {body}", "mov r11, qword ptr [rsp + 24]", "sub r11, qword ptr gs:[rip + __ref_stack_chk_guard]", "jne 4f", "add rsp, 216", "ret", "4:", "call __stack_chk_fail", body = sym c2r_ra_strongroom) */
/* c2r-text: "call {body}", "add rsp, 216", "ret", body = sym c2r_ra_counter) */
/* c2r-text: "call {body}", "add rsp, 216", "ret", body = sym c2r_ra_doorstep) */
/* c2r-text: "call {body}", "add rsp, 216", "ret", body = sym c2r_ra_street) */
/* c2r-mutant: va-guard-unstored */
/* c2r-mutant: va-guard-unread */
typedef __builtin_va_list purse;
extern unsigned long left_by;                   /* where each function finds its way back */
extern long count(int coins, purse *p);         /* the harness's: the coins that are left; it may leave a word changed */
extern void yawn(void);                         /* and one that has no purse, and may do so too */

/* no array of its own, but a list whose address is handed on: it has a guard */
long strongroom(int coins, ...)
{
	purse p;
	long worth;
	__builtin_va_start(p, coins);
	worth = count(coins, &p);
	__builtin_va_end(p);
	left_by = (unsigned long)__builtin_return_address(0);
	return worth;
}
/* the same twice, and neither is to have one */
__attribute__((__no_stack_protector__)) long counter(int coins, ...)
{
	purse p;
	long worth;
	left_by = (unsigned long)__builtin_return_address(0);
	__builtin_va_start(p, coins);
	worth = -count(coins, &p);
	__builtin_va_end(p);
	return worth;
}
__attribute__((__optimize__("no-stack-protector"))) long doorstep(long before, int coins, ...)
{
	purse p;
	long worth;
	left_by = (unsigned long)__builtin_return_address(0);
	__builtin_va_start(p, coins);
	worth = before + count(coins, &p);
	__builtin_va_end(p);
	return worth;
}
/* and one that never starts its list, so there's nothing to guard */
long street(int coins, ...)
{
	yawn();
	left_by = (unsigned long)__builtin_return_address(0);
	return coins * 3L;
}
