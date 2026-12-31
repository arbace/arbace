/* Functions of variable arguments that leave no register as they used it: compiled with `-fzero-call-used-regs=used-gpr` for x86-64. Each starts its list, hands it to the harness and notes its way back. What a call may leave anywhere has to be 0 when they return: those of rsi, rdx, rcx, r8 and r9 that no named argument takes, but not rdx where it's the second word of a result, and eax where there's no result. r11 is cleared by the Rust, whose entry uses it; gcc's functions don't use it and leave it alone. There are one, three, two and three named arguments, the three of `evening` behind the place for its result. The last one, `on_credit`, is let off by its attribute, and nothing is said of its registers: they may hold whatever the harness's function left there, or what they were called with.
   A grocer's shop: prices are added up from a basket. Judged with object-vararg-cleared.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fzero-call-used-regs=used-gpr -fcf-protection=none */
/* c2r-text: "call {body}", "xor r11d, r11d", "xor esi, esi", "xor edx, edx", "xor ecx, ecx", "xor r8d, r8d", "xor r9d, r9d", "add rsp, 216", "ret", body = sym c2r_ra_ring_in) */
/* c2r-text: "call {body}", "xor r11d, r11d", "xor eax, eax", "xor ecx, ecx", "xor r8d, r8d", "xor r9d, r9d", "add rsp, 216", "ret", body = sym c2r_ra_put_away) */
/* c2r-text: "call {body}", "xor r11d, r11d", "xor ecx, ecx", "xor r8d, r8d", "xor r9d, r9d", "add rsp, 216", "ret", body = sym c2r_ra_write_out) */
/* c2r-text: "call {body}", "xor r11d, r11d", "xor r8d, r8d", "xor r9d, r9d", "add rsp, 216", "ret", body = sym c2r_ra_evening) */
/* c2r-text: "call {body}", "add rsp, 216", "ret", body = sym c2r_ra_on_credit) */
/* c2r-mutant: ra-clear-stored */
/* c2r-mutant: ra-clear-skip */
/* c2r-mutant: ra-clear */
typedef __builtin_va_list basket;
extern unsigned long left_by;                   /* where each function finds its way back */
extern long drawer;                             /* what a function without a result leaves */
extern long add_up(int things, basket b);       /* the harness's: the prices that are left, one decimal place each */
extern long dearest(int things, basket b);
struct slip { long due, dearest; };
struct ledger { long due, dearest; int day, till, hand; };

/* a number, from one named argument */
long ring_in(int things, ...)
{
	basket b;
	long due;
	__builtin_va_start(b, things);
	due = add_up(things, b);
	__builtin_va_end(b);
	left_by = (unsigned long)__builtin_return_address(0);
	return due;
}
/* nothing, from three */
void put_away(long shelf, long row, int things, ...)
{
	basket b;
	left_by = (unsigned long)__builtin_return_address(0);
	__builtin_va_start(b, things);
	drawer = shelf - row + add_up(things, b);
	__builtin_va_end(b);
}
/* two words, in two registers, from two; the basket is started twice */
struct slip write_out(int discount, int things, ...)
{
	struct slip s;
	basket b;
	left_by = (unsigned long)__builtin_return_address(0);
	__builtin_va_start(b, things);
	s.dearest = dearest(things, b);
	__builtin_va_end(b);
	__builtin_va_start(b, things);
	s.due = add_up(things, b) - discount;
	__builtin_va_end(b);
	return s;
}
/* more than two words, in memory, whose place takes a register before the three named ones */
struct ledger evening(int day, int till, int things, ...)
{
	struct ledger l = { 0, 0, day, till, day - till };
	basket b, again;
	__builtin_va_start(b, things);
	__builtin_va_copy(again, b);
	l.due = add_up(things, b);
	l.dearest = dearest(things, again);
	__builtin_va_end(again);
	__builtin_va_end(b);
	left_by = (unsigned long)__builtin_return_address(0);
	return l;
}
/* a number again, but this one is let off */
__attribute__((__zero_call_used_regs__("skip"))) long on_credit(int things, int months, ...)
{
	basket b;
	long due;
	__builtin_va_start(b, months);
	due = add_up(things, b) * months;
	__builtin_va_end(b);
	left_by = (unsigned long)__builtin_return_address(0);
	return due;
}
