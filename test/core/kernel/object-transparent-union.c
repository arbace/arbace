/* GNU's transparent union (doc/core/SPEC.md §15.39): an argument of a member's type, a null, a void pointer and a string given for a
   parameter of the union's, directly, through a pointer and to a function of another unit; and GNU's cast to a union, of an
   integer, a float and a pointer. Judged against gcc's object of this file, linked with object-transparent-union.main.c. Arbace's
   own, EPL-1.0. */
/* c2r-mutant: transparent-union */
/* c2r-mutant: union-null */
typedef union { int *one; long *other; const char *text; } either __attribute__((transparent_union));
union word { int i; float f; void *p; };

int outside(either a, int which);

int take(either a) { return a.one ? *a.one : -1; }
int give(int *p) { return take(p); }
int give_long(long *p) { return take(p) + outside(p, 1); }
int give_void(void *p) { return take(p); }
int give_none(void) { return take(0); }
int give_text(void) { return outside("text", 2); }
int whole(int *p) { either e; e.one = p; return take(e); }
int through(int (*f)(either), int *p) { return f(p); }

int as_int(int i) { union word w = (union word)i; return w.i; }
float as_float(float f) { return ((union word)f).f; }
void *as_ptr(void *p) { union word w; w = (union word)p; return w.p; }
