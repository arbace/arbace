/* A tally in a cell that is as wide as the builtin's name says, handed over by a pointer to another type: to the other sign, to void, to a part of the cell. gcc declares
   the overflow builtins that name a type with a prototype, so the pointer becomes one to that type, the whole cell is written, and whether the result fits is asked of
   that type, not of the pointer's (doc/core/SPEC.md §15.3). Judged against gcc's object of this file, linked with object-overflow-room.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: overflow-room */
/* c2r-text: *mut u64 */
#pragma GCC diagnostic warning "-Wincompatible-pointer-types" /* the part's: an error unless asked otherwise */
int lent(void) { int m; unsigned b = 0; int over = __builtin_uadd_overflow(b, -1, &m); return over * 10 + (m == -1); }
int turn(int how, long a, int b, unsigned *cell)
{
	return how == 0 ? __builtin_sadd_overflow(a, b, cell) : how == 1 ? __builtin_ssub_overflow(a, b, cell) : __builtin_smul_overflow(a, b, cell);
}
int turn_wide(int how, unsigned long a, int b, long long *cell)
{
	return how == 0 ? __builtin_uaddll_overflow(a, b, cell) : how == 1 ? __builtin_usubll_overflow(a, b, cell) : __builtin_umulll_overflow(a, b, cell);
}
int pour(int how, unsigned long a, int b, void *cell)
{
	return how == 0 ? __builtin_uaddl_overflow(a, b, cell) : how == 1 ? __builtin_usubl_overflow(a, b, cell) : __builtin_umull_overflow(a, b, cell);
}
int pour_int(int how, long a, int b, void *cell)
{
	return how == 0 ? __builtin_uadd_overflow(a, b, cell) : how == 1 ? __builtin_usub_overflow(a, b, cell) : __builtin_umul_overflow(a, b, cell);
}
int part(int how, long a, int b, short *cell)
{
	return how == 0 ? __builtin_saddl_overflow(a, b, cell) : how == 1 ? __builtin_ssubl_overflow(a, b, cell) : __builtin_smull_overflow(a, b, cell);
}
int part_long(int how, long a, int b, int *cell)
{
	return how == 0 ? __builtin_saddll_overflow(a, b, cell) : how == 1 ? __builtin_ssubll_overflow(a, b, cell) : __builtin_smulll_overflow(a, b, cell);
}
/* the bare builtin's type is the pointer's */
int bare(long a, int b, int *cell) { return __builtin_add_overflow(a, b, cell); }
