/* What stands near object-stack-down-asked.c's shapes and is refused in an object by name (doc/core/SPEC.md §15.71): an operand that isn't always worked out, and one worked out after a call. Arbace's own, EPL-1.0. */
/* c2r-mutant: down-lift */
/* c2r-refused: memory of a length known at run time in a condition */
/* c2r-refused: memory of a length known at run time inside an expression, behind an operand that is no name or number */
extern void use(void *); extern int next(void);
#define ROOM(n) ({ char *p = __builtin_alloca(n); use(p); next(); })
int second(int n) { if (n > 3 && ROOM(n)) return 1; return next(); }
int either(int n) { if (n > 3 || ROOM(n)) return 1; return next(); }
int one_arm(int n) { if (n > 3 ? ROOM(n) : 2) return 1; return next(); }
int after_call(int n) { return next() + ROOM(n); }
