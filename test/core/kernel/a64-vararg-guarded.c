/* Functions of variable arguments and the guard on the stack, for aarch64 with `-fstack-protector-strong -mstack-protector-guard=sysreg -mstack-protector-guard-reg=tpidr_el0 -mstack-protector-guard-offset=24`: the guard is the word 24 bytes behind what tpidr_el0 points to. `rounds` has no array, but its list's address goes to the harness, and that's enough for a guard, which lies directly behind the list's 32 bytes. `yard` and `office` do the same and are let off, one by no_stack_protector, the other by optimize("no-stack-protector"); `gate` never starts its list, so it has none either. Each notes its way back.
   A night watchman's walk: doors are counted. Judged with a64-vararg-guarded.main.c. Compiled without -ffreestanding: with it Alpine's gcc turns the guard off by itself. Arbace's own, EPL-1.0. */
/* c2r-flags: -fstack-protector-strong -mstack-protector-guard=sysreg -mstack-protector-guard-reg=tpidr_el0 -mstack-protector-guard-offset=24 */
/* c2r-gcc-hosted */
/* c2r-text: "stp x29, x30, [sp, -128]!", "mov x29, sp" */
/* c2r-text: "str x7, [sp, 120]", "mrs x16, tpidr_el0", "ldr x16, [x16, 24]", "str x16, [sp, 48]", "add x16, sp, 128" */
/* c2r-text: "bl {body}", "ldr x17, [sp, 48]", "mrs x16, tpidr_el0", "ldr x16, [x16, 24]", "subs x17, x17, x16", "mov x16, 0", "b.ne 4f", "ldp x29, x30, [sp], 128", "ret", "4:", "bl __stack_chk_fail", body = sym c2r_ra_rounds) */
/* c2r-text: "bl {body}", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_yard) */
/* c2r-text: "bl {body}", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_office) */
/* c2r-text: "bl {body}", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_gate) */
/* c2r-mutant: va-guard-unstored */
/* c2r-mutant: va-guard-unread */
typedef unsigned long word;
typedef __builtin_va_list list;
extern word way;                                /* where each function finds its way back */
extern long walk(int doors, list *l);           /* the harness's: the numbers on the doors; it may leave a word changed */
extern void nod(void);                          /* and one that has no list, and may do so too */

/* no array of its own, but a list whose address is handed on: it has a guard */
long rounds(int doors, ...)
{
	list l;
	long found;
	way = (word)__builtin_return_address(0);
	__builtin_va_start(l, doors);
	found = walk(doors, &l);
	__builtin_va_end(l);
	return found;
}
/* the same twice, and neither is to have one */
__attribute__((__no_stack_protector__)) long yard(int lamps, int doors, ...)
{
	list l;
	long found;
	__builtin_va_start(l, doors);
	found = walk(doors, &l) + lamps;
	__builtin_va_end(l);
	way = (word)__builtin_return_address(0);
	return found;
}
__attribute__((__optimize__("no-stack-protector"))) long office(int doors, ...)
{
	list l;
	long found;
	way = (word)__builtin_return_address(0);
	__builtin_va_start(l, doors);
	found = walk(doors, &l) * 2;
	__builtin_va_end(l);
	return found;
}
/* and one that never starts its list, so there's nothing to guard */
long gate(int doors, ...)
{
	way = (word)__builtin_return_address(0);
	nod();
	return doors + 1L;
}
