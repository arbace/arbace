extern int shared_obj;
/* `one` here is this unit's own function of that symbol, not a.c's `one` */
int one(int x) { return -x; }
int shared_fn(int x) { shared_obj *= 10; return x + shared_obj + one(1); }
int swap_a(void) { return 1; }
int swap_b(void) { return 2; }
/* a static function of a symbol's C name beside the symbol */
static int sq(int x) { return x * x; }
int two(int x) __asm__("tag_sq");
int two(int x) { return sq(x) + 1; }
int hidden_name __asm__("only_here") = 9;
