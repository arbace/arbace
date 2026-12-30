/* K3 (doc/core/SPEC.md §15.52): an alias of a function declared by a type's name alone, `extern __typeof (f) g`: in form an object's
   declaration, and a function's alias. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-alias-typeof.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: alias-typeof */
/* a prototype before it; one the harness has its own of; an alias of an alias */
long area(int, short);
long area_plain(int w, short h) { return (long)w * h; }
extern __typeof(area_plain) area __attribute__((weak, alias("area_plain")));
extern __typeof(area_plain) border __attribute__((weak, alias("area_plain")));
extern __typeof__(area) surface __attribute__((alias("area")));
/* of an internal function, and of a weak one */
static unsigned half(unsigned n) { return n / 2; }
extern __typeof__(half) halved __attribute__((alias("half"))), halved_weak __attribute__((weak, alias("half")));
__attribute__((weak)) unsigned spare(unsigned n) { return n + 100; }
extern __typeof__(spare) kept __attribute__((alias("spare")));
/* of a function of `...` */
int largest(int n, ...)
{
	__builtin_va_list ap;
	int top = 0;
	__builtin_va_start(ap, n);
	while (n-- > 0) { int v = __builtin_va_arg(ap, int); if (v > top) top = v; }
	__builtin_va_end(ap);
	return top;
}
extern __typeof__(largest) top_of __attribute__((weak, alias("largest")));
/* called, compared, and held by a constant */
static const struct step { unsigned (*run)(unsigned); int times; } steps[] = { { halved, 2 }, { kept, 1 }, { halved_weak, 1 } };
unsigned walk(unsigned n) { for (int i = 0; i < 3; i++) for (int t = 0; t < steps[i].times; t++) n = steps[i].run(n); return n; }
long room(int w) { return area(w, 3) * 1000 + border(w, 3) + surface(w, -1); }
int most(int a) { return top_of(3, a, 7, -a); }
int same(void) { return surface == area_plain; }
