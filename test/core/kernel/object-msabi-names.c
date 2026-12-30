/* K3 (doc/core/SPEC.md §15.50): GNU's ms_abi after a `*` in a type name, before the declarator's parenthesis: the function's the name leads
   to, in _Generic, a compound literal and __builtin_types_compatible_p as in a cast and a declaration. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-msabi-names.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: abi-c */
#define MS __attribute__((ms_abi))
extern int *MS far_on(int *, int);
extern int *near_on(int *, int);
int which(void)
{
	return _Generic(&far_on, int *(*)(int *, int): 1, int *MS (*)(int *, int): 2, default: 3) * 10 +
	       _Generic(&near_on, int *MS (*)(int *, int): 1, int *(*)(int *, int): 2, default: 3);
}
int alike(void) { return __builtin_types_compatible_p(__typeof__(far_on) *, int *MS (*)(int *, int)); }
int by_literal(int *a) { return *(int *MS (*)(int *, int)){ far_on }(a, 2) + 1; }
