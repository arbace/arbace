/* Where memory of a length known only at run time is refused in an object, by name (doc/core/SPEC.md §15.71): the rest of the function can't be cut off there. Arbace's own, EPL-1.0. */
/* c2r-refused: memory of a length known at run time in a loop, whose next pass would find the stack lower */
/* c2r-refused: memory of a length known at run time in an arm of a switch */
/* c2r-refused: memory of a length known at run time in both arms of an if */
/* c2r-refused: memory of a length known at run time whose length asks for more of it */
/* c2r-refused: memory of a length known at run time in a block whose local spot is addressed before it */
/* c2r-refused: memory of a length known at run time in a function of a section, the rest of which names c2r_va, of a type c2r has no name for */
extern void use(void *); extern int next(void); extern long far(void *);
void rounds(int n) { while (next()) { char lap[n]; use(lap); } }
void asked(int n) { while (({ char *p = __builtin_alloca(n); use(p); next(); })) use(0); }
void rows(int n) { for (int i = 1; i < n; i++) use(__builtin_alloca(i)); }
void either(int n) { if (n > 9) use(__builtin_alloca(n)); else use(__builtin_alloca(n + 1)); use(&n); }
void chosen(int k, int n) { switch (k) { case 1: next(); break; case 4: use(__builtin_alloca(n)); break; default: use(0); } }
void more(int n) { use(__builtin_alloca(far(__builtin_alloca(n)))); }
int held(int on, int n) { int r = 0; if (on) { int spot = 1; use(&spot); char *p = __builtin_alloca(n); use(p); r = spot; } return r + next(); }
__attribute__((section("apart"))) int listed(int n, ...) { char *p = __builtin_alloca(n); use(p); __builtin_va_list l; __builtin_va_start(l, n); int r = __builtin_va_arg(l, int); __builtin_va_end(l); return r; }
