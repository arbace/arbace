/* A _Bool of a static's initializer from a null pointer cast twice (doc/core/SPEC.md §62), in an object: `(struct s *)(void *)0` was 1.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-null-bool.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: null-bool */
struct s { int n; };
struct flags { _Bool a, b, c, d, e; };
extern struct s one;
_Bool alone = (struct s *)(void *)0;
struct flags part = { (struct s *)(void *)0, (struct s *)0, (void (*)(void))(void *)0, &one, (struct s *)8 };
_Bool row[6] = { (char *)(struct s *)(void *)0, (void *)(struct s *)0, (struct s *)(char *)4096, (struct s *)1,
	(void *)(void (*)(void))(void *)0, (int (*)(int))(void (*)(void))(void *)0 };
_Bool made(void) { return (struct s *)(void *)0; }
