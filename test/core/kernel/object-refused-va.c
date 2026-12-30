/* What c2r refuses by name of va_list values (doc/core/SPEC.md §15.3's variadics), a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a va_list as a condition */
/* c2r-refused: a va_list converted */
/* c2r-refused: a va_list stored behind a pointer outside a variadic definition */
/* c2r-refused: a va_list passed to a variadic function's ... */
/* c2r-refused: va_arg of a va_list not an own object */
/* c2r-refused: va_arg of */
/* c2r-refused: a va_list stored into an object that holds no VaList */
/* c2r-refused: va_start of a va_list not an own object */
/* c2r-printed: names */
typedef __builtin_va_list va_list;
struct hv { va_list ap; int k; };
extern int printed(const char *, ...);
int asks(va_list ap) { return ap ? 1 : 0; }
char *as_bytes(va_list ap) { return (char *)ap; }
int (*names(void))(const char *, ...) { return printed; }
void copies(va_list *p, va_list q) { __builtin_va_copy(*p, q); }
int passes(int n, ...) { va_list ap; __builtin_va_start(ap, n); int r = printed("%p", ap); __builtin_va_end(ap); return r; }
int in_member(struct hv *h) { return __builtin_va_arg(h->ap, int); }
int (*of_function(va_list ap))(int) { return __builtin_va_arg(ap, int (*)(int)); }
void into_member(struct hv *h, va_list q) { __builtin_va_copy(h->ap, q); }
int starts_static(int n, ...) { static va_list s; __builtin_va_start(s, n); return __builtin_va_arg(s, int); }
